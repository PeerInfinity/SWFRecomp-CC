// avm2_date.c — the AVM2 `Date` class (ECMA-262 §15.9 + the AS3 surface).
//
// Replaces the three-method stub that lived in avm2_amf.c (getTime/valueOf/
// toString, bolted on so AMF round-trips could carry a timestamp). The date
// math is the same ECMA-262 §15.9.1 algebra AVM1 uses
// (actionmodern/date.c); this file re-implements it against Avm2Value so the
// two runtimes stay independent.
//
// Three things about this file are load-bearing and easy to break:
//
//  1. EVERY prototype-facing method resolves its receiver through
//     avm2_date_ext_of(), which returns NULL for a non-Date. It must never
//     coerce. `Date.prototype.toString()` passes Date.prototype itself as the
//     receiver, and Date.prototype is a plain Object — a coercing helper would
//     call toString on it, re-entering this function until the stack dies.
//     That exact crash landed once already (see
//     avm2-prototype-toString-self-coercion in the investigation docs).
//
//  2. Arities registered on Date.prototype come from the corpus, not from
//     ECMA-262. They happen to agree for Date (all getters 0, setTime 1,
//     setMonth 2) but the rule still holds — see FLASH_BUGS_REPLICATED.md
//     §"[AVM2] Function.length on builtins deviates from ECMA-262".
//
//  3. Local time is ECMA-262 LocalTZA + DaylightSavingTA(t), both read from
//     the C library per timestamp (ensure_tza / dst_ta). The harness pins
//     TZ=NPT-5:45 (Nepal, no DST), where this is a single fixed offset, so
//     almost every test sees one whole-run offset. The avmplus ecma3/Date
//     rows whose Flash goldens were captured in US Pacific time run with
//     test.toml `mock_timezone = "PST8PDT,M3.2.0,M11.1.0"` (flash_fixes):
//     Windows FP32 applies the CURRENT US DST rule to every year, which is
//     what that POSIX rule spelling gives glibc. (The old fixed-offset model
//     read the offset at the real wall clock, so a DST zone made results
//     depend on the season of the run, and it never applied DST to a
//     setMinutes/setHours result.)
//
// getYear/setYear are deliberately absent: AS3 dropped them, and
// ecma3/Expressions/e11_2_1_1 asserts `typeof Date.prototype.getYear ==
// "undefined"`.

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <avm2/avm2_class.h>
#include <avm2/avm2_error.h>
#include <avm2/avm2_globals.h>
#include <avm2/avm2_main.h>
#include <avm2/avm2_object.h>
#include <avm2/avm2_ops.h>

#ifndef MOCK_DATE_TIME
#define MOCK_DATE_TIME 981152406000ll
#endif

#define MS_PER_DAY 86400000.0
#define MS_PER_HOUR 3600000.0
#define MS_PER_MINUTE 60000.0
#define MS_PER_SECOND 1000.0

// ---------------------------------------------------------------------------
// ECMA-262 §15.9.1 day-number / time-value algebra
// ---------------------------------------------------------------------------

static double day_number(double t) { return floor(t / MS_PER_DAY); }

static double time_within_day(double t)
{
	double r = fmod(t, MS_PER_DAY);
	if (r < 0.0) r += MS_PER_DAY;
	return r + 0.0;
}

static int days_in_year(double y)
{
	double m4 = fmod(y, 4.0);
	if (m4 != 0.0) return 365;
	if (fmod(y, 100.0) != 0.0) return 366;
	if (fmod(y, 400.0) != 0.0) return 365;
	return 366;
}

static double day_from_year(double y)
{
	return 365.0 * (y - 1970.0) + floor((y - 1969.0) / 4.0)
	     - floor((y - 1901.0) / 100.0) + floor((y - 1601.0) / 400.0);
}

static double year_from_time(double t)
{
	double day = day_number(t);
	double y = floor(day / 365.2425) + 1970.0;
	while (day_from_year(y + 1.0) <= day) y += 1.0;
	while (day_from_year(y) > day) y -= 1.0;
	return y;
}

static int in_leap_year(double t)
{
	return days_in_year(year_from_time(t)) == 366 ? 1 : 0;
}

static double day_within_year(double t)
{
	return day_number(t) - day_from_year(year_from_time(t));
}

static const int MONTH_START[2][13] = {
	{ 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 },
	{ 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366 },
};

static int month_from_time(double t)
{
	double dwy = day_within_year(t);
	int leap = in_leap_year(t);
	for (int m = 11; m >= 0; m--)
	{
		if (dwy >= (double) MONTH_START[leap][m]) return m;
	}
	return 0;
}

static double date_from_time(double t)
{
	int leap = in_leap_year(t);
	int m = month_from_time(t);
	return day_within_year(t) - (double) MONTH_START[leap][m] + 1.0;
}

static double week_day(double t)
{
	// 1970-01-01 was a Thursday (4).
	double d = fmod(day_number(t) + 4.0, 7.0);
	if (d < 0.0) d += 7.0;
	return d + 0.0;
}

static double hour_from_time(double t)
{
	double r = fmod(floor(t / MS_PER_HOUR), 24.0);
	if (r < 0.0) r += 24.0;
	return r + 0.0;
}

static double min_from_time(double t)
{
	double r = fmod(floor(t / MS_PER_MINUTE), 60.0);
	if (r < 0.0) r += 60.0;
	return r + 0.0;
}

static double sec_from_time(double t)
{
	double r = fmod(floor(t / MS_PER_SECOND), 60.0);
	if (r < 0.0) r += 60.0;
	return r + 0.0;
}

static double ms_from_time(double t)
{
	double r = fmod(t, MS_PER_SECOND);
	if (r < 0.0) r += MS_PER_SECOND;
	return floor(r) + 0.0;
}

// ToInteger, but NaN/Infinity pass through (MakeTime/MakeDay want them to).
static double to_integer(double x)
{
	if (isnan(x)) return NAN;
	if (isinf(x)) return x;
	return trunc(x);
}

static double make_time(double hour, double min, double sec, double ms)
{
	if (!isfinite(hour) || !isfinite(min) || !isfinite(sec) || !isfinite(ms))
	{
		return NAN;
	}
	return trunc(hour) * MS_PER_HOUR + trunc(min) * MS_PER_MINUTE
	     + trunc(sec) * MS_PER_SECOND + trunc(ms);
}

static double make_day(double year, double month, double date)
{
	if (!isfinite(year) || !isfinite(month) || !isfinite(date)) return NAN;
	year = trunc(year);
	month = trunc(month);
	date = trunc(date);
	double y = year + floor(month / 12.0);
	double m = fmod(month, 12.0);
	if (m < 0.0) m += 12.0;
	int mi = (int) m;
	int leap = days_in_year(y) == 366 ? 1 : 0;
	return day_from_year(y) + (double) MONTH_START[leap][mi] + date - 1.0;
}

static double make_date(double day, double time_v)
{
	if (!isfinite(day) || !isfinite(time_v)) return NAN;
	return day * MS_PER_DAY + time_v;
}

// ECMA-262 §15.9.1.14 TimeClip.
static double time_clip(double t)
{
	if (!isfinite(t)) return NAN;
	if (fabs(t) > 8.64e15) return NAN;
	return trunc(t) + 0.0;
}

// ---------------------------------------------------------------------------
// Local time zone (fixed offset — see the header comment)
// ---------------------------------------------------------------------------

static double g_local_tza_ms = 0.0;   // LocalTZA: the STANDARD-time offset
static int g_tza_init = 0;

// Total UTC offset (standard + DST) the C library reports for instant `t`
// (ms since the epoch). Returns NAN when the instant cannot be converted.
static double c_offset_ms_at(double t)
{
	double secs = floor(t / 1000.0);
	if (!(secs > -8.64e12 && secs < 8.64e12)) return NAN;
	time_t tt = (time_t) secs;
	struct tm local_tm;
	if (localtime_r(&tt, &local_tm) == NULL) return NAN;
	// Re-read the broken-down LOCAL fields as if they were UTC (this file's
	// own §15.9.1 algebra, not timegm(): that is not declared under the
	// runtime's -std flags, and an implicit-int timegm truncates every
	// pre-1901 / post-2038 instant). The difference is the offset at `tt`.
	double as_utc = make_date(make_day(local_tm.tm_year + 1900.0, local_tm.tm_mon,
	                                   local_tm.tm_mday),
	                          make_time(local_tm.tm_hour, local_tm.tm_min,
	                                    local_tm.tm_sec, 0.0));
	return as_utc - secs * 1000.0;
}

static void ensure_tza(void)
{
	if (g_tza_init) return;
	g_tza_init = 1;
	// LocalTZA (ECMA-262 §15.9.1.8) is the standard-time offset. Sample the
	// current year's January and July, whatever the date is now: the smaller
	// offset is standard time in either hemisphere (equal in a zone without
	// DST, e.g. the NPT pin). Same rule as AVM1's date_ensure_tza (date.c).
	double year_start = day_from_year(year_from_time((double) (MOCK_DATE_TIME))) * MS_PER_DAY;
	double jan = c_offset_ms_at(year_start + MS_PER_DAY);
	double jul = c_offset_ms_at(year_start + 182.0 * MS_PER_DAY);
	if (isnan(jan)) jan = 0.0;
	if (isnan(jul)) jul = jan;
	g_local_tza_ms = jan < jul ? jan : jul;
}

// DaylightSavingTA(t) (§15.9.1.9): the host's DST adjustment at UTC instant t.
static double dst_ta(double t)
{
	ensure_tza();
	if (isnan(t)) return 0.0;
	double off = c_offset_ms_at(t);
	if (isnan(off)) return 0.0;
	return off - g_local_tza_ms;
}

static double local_time(double t)
{
	ensure_tza();
	return t + g_local_tza_ms + dst_ta(t);
}

static double utc_time(double t)
{
	ensure_tza();
	double std = t - g_local_tza_ms;
	double u = std - dst_ta(std);
	// The hour that clocks skip in spring: AVM2 reads it with the standard
	// offset (2:30 becomes 3:30). ECMA-262's formula, which AVM1 follows, gives
	// 1:30. FP32: regression/avm2_date_clock_changes, avm1_date_clock_changes.
	if (u != std && dst_ta(u) == 0.0) return std;
	return u;
}

// ---------------------------------------------------------------------------
// Receiver access — never coercing (see header note 1)
// ---------------------------------------------------------------------------

Avm2DateExt* avm2_date_ext_of(Avm2Value v)
{
	if (v.kind != AVM2_VALUE_OBJECT || v.u.obj == NULL) return NULL;
	Avm2Context* ctx = avm2_get_context();
	if (ctx->builtins.date_class == NULL) return NULL;
	for (Avm2Class* c = v.u.obj->cls; c != NULL; c = c->super_class)
	{
		if (c == ctx->builtins.date_class)
		{
			return (Avm2DateExt*) v.u.obj->native_ext;
		}
	}
	return NULL;
}

// Borrowed-receiver state. Flash lets a plain object borrow the prototype
// methods and keep a working time value:
//
//   function MyDate(v) { this.setTime = Date.prototype.setTime;
//                        this.getTime = Date.prototype.getTime; }
//   var d = new MyDate(0); d.setTime(946684800000); d.getTime()  // -> the same
//
// (ecma3/Date/e15_9_5_23_3_rt asserts exactly that round-trip; the sibling
// ecma3/Exceptions/date_00{1,3,4}_rt assert that a borrowed receiver which was
// never set reads NaN / "Invalid Date".) So a non-Date object receiver keeps
// its time value in a hidden, non-enumerable own property.
//
// Both helpers below MUST stay raw own-slot accesses. The receiver of
// `Date.prototype.toString()` is Date.prototype itself, so anything that
// coerces the receiver — or walks a prototype chain into a getter — would
// recurse until the stack dies.
#define DATE_MILLIS_PROP "__avm2_date_millis__"
#define DATE_MILLIS_PROP_LEN ((uint32_t) (sizeof(DATE_MILLIS_PROP) - 1))

static double this_millis(Avm2Activation* act)
{
	Avm2DateExt* ext = avm2_date_ext_of(act->this_val);
	if (ext != NULL) return ext->millis;
	if (act->this_val.kind == AVM2_VALUE_OBJECT && act->this_val.u.obj != NULL)
	{
		Avm2Value* v = avm2_object_find_dynamic(act->this_val.u.obj,
		                                        DATE_MILLIS_PROP,
		                                        DATE_MILLIS_PROP_LEN);
		if (v != NULL && v->kind == AVM2_VALUE_NUMBER) return v->u.d;
	}
	return NAN;
}

static double store_millis(Avm2Activation* act, double t)
{
	Avm2DateExt* ext = avm2_date_ext_of(act->this_val);
	if (ext != NULL)
	{
		ext->millis = t;
	}
	else if (act->this_val.kind == AVM2_VALUE_OBJECT
	         && act->this_val.u.obj != NULL)
	{
		Avm2DynProp* p = avm2_object_set_dynamic(act->ctx,
		                                         act->this_val.u.obj,
		                                         DATE_MILLIS_PROP,
		                                         DATE_MILLIS_PROP_LEN,
		                                         avm2_number(t));
		if (p != NULL) p->dont_enum = 1;
	}
	return t;
}

static double arg_num(Avm2Activation* act, uint32_t i)
{
	if (i >= act->argc) return NAN;
	return avm2_coerce_to_number(act->ctx, act->args[i]);
}

// ---------------------------------------------------------------------------
// Getters
// ---------------------------------------------------------------------------

typedef enum
{
	FLD_FULLYEAR,
	FLD_MONTH,
	FLD_DATE,
	FLD_DAY,
	FLD_HOURS,
	FLD_MINUTES,
	FLD_SECONDS,
	FLD_MS,
} DateField;

static double field_of(double t, DateField f)
{
	switch (f)
	{
		case FLD_FULLYEAR: return year_from_time(t);
		case FLD_MONTH:    return (double) month_from_time(t);
		case FLD_DATE:     return date_from_time(t);
		case FLD_DAY:      return week_day(t);
		case FLD_HOURS:    return hour_from_time(t);
		case FLD_MINUTES:  return min_from_time(t);
		case FLD_SECONDS:  return sec_from_time(t);
		case FLD_MS:       return ms_from_time(t);
	}
	return NAN;
}

static Avm2Value get_field(Avm2Activation* act, DateField f, int utc)
{
	double t = this_millis(act);
	if (isnan(t)) return avm2_number(NAN);
	return avm2_number(field_of(utc ? t : local_time(t), f));
}

#define DATE_GETTER(fn_name, field, utc)                                       \
	static Avm2Value fn_name(Avm2Activation* act)                              \
	{                                                                          \
		return get_field(act, field, utc);                                     \
	}

DATE_GETTER(date_get_full_year,        FLD_FULLYEAR, 0)
DATE_GETTER(date_get_month,            FLD_MONTH,    0)
DATE_GETTER(date_get_date,             FLD_DATE,     0)
DATE_GETTER(date_get_day,              FLD_DAY,      0)
DATE_GETTER(date_get_hours,            FLD_HOURS,    0)
DATE_GETTER(date_get_minutes,          FLD_MINUTES,  0)
DATE_GETTER(date_get_seconds,          FLD_SECONDS,  0)
DATE_GETTER(date_get_milliseconds,     FLD_MS,       0)
DATE_GETTER(date_get_utc_full_year,    FLD_FULLYEAR, 1)
DATE_GETTER(date_get_utc_month,        FLD_MONTH,    1)
DATE_GETTER(date_get_utc_date,         FLD_DATE,     1)
DATE_GETTER(date_get_utc_day,          FLD_DAY,      1)
DATE_GETTER(date_get_utc_hours,        FLD_HOURS,    1)
DATE_GETTER(date_get_utc_minutes,      FLD_MINUTES,  1)
DATE_GETTER(date_get_utc_seconds,      FLD_SECONDS,  1)
DATE_GETTER(date_get_utc_milliseconds, FLD_MS,       1)

static Avm2Value date_get_time(Avm2Activation* act)
{
	return avm2_number(this_millis(act));
}

static Avm2Value date_get_timezone_offset(Avm2Activation* act)
{
	double t = this_millis(act);
	if (isnan(t)) return avm2_number(NAN);
	return avm2_number((t - local_time(t)) / MS_PER_MINUTE + 0.0);
}

// ---------------------------------------------------------------------------
// Setters
// ---------------------------------------------------------------------------
//
// ECMA-262 §15.9.5.23-.42 all share one shape: read the current broken-down
// fields (in local or UTC time), overwrite a contiguous run of them from the
// arguments actually supplied, and recombine. `first` names the leftmost
// field the method can set; `count` is how many it accepts.

typedef enum
{
	SET_YEAR,   // year, month, date
	SET_MONTH,  // month, date
	SET_DATE,   // date
	SET_HOURS,  // hours, min, sec, ms
	SET_MIN,    // min, sec, ms
	SET_SEC,    // sec, ms
	SET_MS,     // ms
} SetKind;

// `helper` is the frame name of the private playerglobal method behind the
// setter: avmplus implements setX(...args) as `_setX.apply(this, args)`, and an
// argument whose valueOf throws is coerced under both frames
// (avm2/date_invalid).
static Avm2Value date_set_fields(Avm2Activation* act, SetKind kind, int utc,
                                 const Avm2MethodRef* helper)
{
	static const Avm2MethodRef apply_ref =
		{ NULL, NULL, "Function/http://adobe.com/AS3/2006/builtin::apply", 0, 0 };
	Avm2Context* ctx = act->ctx;
	double t = this_millis(act);

	// With no argument FP sets nothing and returns the time value.
	if (act->argc == 0) return avm2_number(t);

	int invalid = 0;
	// §15.9.5.40/.41: setFullYear alone rebuilds from +0 when the time value
	// is NaN. Every other setter propagates NaN.
	if (isnan(t))
	{
		if (kind == SET_YEAR) t = 0.0;
		else invalid = 1;
	}
	else if (!utc)
	{
		t = local_time(t);
	}

	// year, month, date, hours, minutes, seconds, milliseconds
	double f[7] = { NAN, NAN, NAN, NAN, NAN, NAN, NAN };
	if (!invalid)
	{
		f[0] = year_from_time(t);
		f[1] = (double) month_from_time(t);
		f[2] = date_from_time(t);
		f[3] = hour_from_time(t);
		f[4] = min_from_time(t);
		f[5] = sec_from_time(t);
		f[6] = ms_from_time(t);
	}
	static const uint8_t first[] = { 0, 1, 2, 3, 4, 5, 6 };
	static const uint8_t last[] = { 2, 2, 2, 6, 6, 6, 6 };

	// Arguments are coerced in order, surplus ones included, up to the first
	// that is NaN: that one settles the result and the rest never run.
	avm2_callstack_push(ctx, &apply_ref, NULL);
	avm2_callstack_push(ctx, helper, NULL);
	for (uint32_t i = 0; i < act->argc; i++)
	{
		double v = arg_num(act, i);
		if (isnan(v))
		{
			invalid = 1;
			break;
		}
		uint32_t at = first[kind] + i;
		if (at <= last[kind]) f[at] = to_integer(v);
	}
	avm2_callstack_pop(ctx);
	avm2_callstack_pop(ctx);
	if (invalid) return avm2_number(store_millis(act, NAN));

	double newv = make_date(make_day(f[0], f[1], f[2]),
	                        make_time(f[3], f[4], f[5], f[6]));
	if (!utc) newv = utc_time(newv);
	return avm2_number(store_millis(act, time_clip(newv)));
}

#define DATE_SETTER(fn_name, kind, utc, helper)                                \
	static Avm2Value fn_name(Avm2Activation* act)                              \
	{                                                                          \
		static const Avm2MethodRef ref =                                       \
			{ NULL, NULL, "Date/" helper, 0, 0 };                              \
		return date_set_fields(act, kind, utc, &ref);                          \
	}

DATE_SETTER(date_set_full_year,        SET_YEAR,  0, "_setFullYear")
DATE_SETTER(date_set_month,            SET_MONTH, 0, "_setMonth")
DATE_SETTER(date_set_date,             SET_DATE,  0, "_setDate")
DATE_SETTER(date_set_hours,            SET_HOURS, 0, "_setHours")
DATE_SETTER(date_set_minutes,          SET_MIN,   0, "_setMinutes")
DATE_SETTER(date_set_seconds,          SET_SEC,   0, "_setSeconds")
DATE_SETTER(date_set_milliseconds,     SET_MS,    0, "_setMilliseconds")
DATE_SETTER(date_set_utc_full_year,    SET_YEAR,  1, "_setUTCFullYear")
DATE_SETTER(date_set_utc_month,        SET_MONTH, 1, "_setUTCMonth")
DATE_SETTER(date_set_utc_date,         SET_DATE,  1, "_setUTCDate")
DATE_SETTER(date_set_utc_hours,        SET_HOURS, 1, "_setUTCHours")
DATE_SETTER(date_set_utc_minutes,      SET_MIN,   1, "_setUTCMinutes")
DATE_SETTER(date_set_utc_seconds,      SET_SEC,   1, "_setUTCSeconds")
DATE_SETTER(date_set_utc_milliseconds, SET_MS,    1, "_setUTCMilliseconds")

static Avm2Value date_set_time(Avm2Activation* act)
{
	return avm2_number(store_millis(act, time_clip(arg_num(act, 0))));
}

// ---------------------------------------------------------------------------
// String formats
// ---------------------------------------------------------------------------

static const char* const DAY_NAMES[7] = { "Sun", "Mon", "Tue", "Wed",
                                          "Thu", "Fri", "Sat" };
static const char* const MONTH_NAMES[12] = { "Jan", "Feb", "Mar", "Apr",
                                             "May", "Jun", "Jul", "Aug",
                                             "Sep", "Oct", "Nov", "Dec" };

// Flash's zone suffix: "GMT+0545" / "GMT-0800".
static void format_zone(char* buf, size_t n, double utc_ms)
{
	ensure_tza();
	double off_min = (g_local_tza_ms + dst_ta(utc_ms)) / MS_PER_MINUTE;
	char sign = off_min < 0.0 ? '-' : '+';
	int abs_min = (int) fabs(off_min);
	snprintf(buf, n, "GMT%c%02d%02d", sign, abs_min / 60, abs_min % 60);
}

// Every one of these formats is pinned by a test, and the pin is almost
// always "Date.parse(d.toXString()) round-trips", not a literal comparison:
//
//   e15_9_5_2  toString   — Date.parse(now.toString()) within 1s of valueOf
//   e15_9_5_42 toUTCString— same, and exact for fixed timestamps
//   e15_9_5_5  toLocale*  — Date.parse(d.toLocaleString()) EXACTLY == d
//   e15_9_5_3  toDateString — parses back to local midnight
//   e15_9_5_4  toTimeString — equals toString with toDateString's prefix and
//                             the trailing year sliced off, so the two must
//                             agree character-for-character in the middle
//   e15_9_5_7  toLocaleTimeString — only asserts typeof/length; its
//                             "expected" value is the harness's own error
//                             sentinel, produced because toString does NOT
//                             begin with toDateString (year placement differs)
//
// So toLocaleString deliberately omits an AM/PM marker: our parser (like
// Flash's) has no token for one, and the round-trip is what is asserted.
typedef enum
{
	FMT_FULL,           // toString:           Sat Feb 3 04:05:06 GMT+0545 2001
	FMT_UTC,            // toUTCString:        Sat Feb 3 04:05:06 2001 UTC
	FMT_LOCALE,         // toLocaleString:     Sat Feb 3 2001 04:05:06
	FMT_DATE,           // toDateString:       Sat Feb 3 2001
	FMT_TIME,           // toTimeString:       04:05:06 GMT+0545
	FMT_LOCALE_TIME,    // toLocaleTimeString: 04:05:06
} DateFormat;

static Avm2Value format_date(Avm2Activation* act, DateFormat fmt)
{
	Avm2Context* ctx = act->ctx;
	double m = this_millis(act);
	if (isnan(m))
	{
		return avm2_string(avm2_string_from_literal(ctx, "Invalid Date"));
	}
	double t = (fmt == FMT_UTC) ? m : local_time(m);
	int wd = (int) week_day(t);
	int mo = month_from_time(t);
	int d = (int) date_from_time(t);
	double y = year_from_time(t);
	int hh = (int) hour_from_time(t);
	int mi = (int) min_from_time(t);
	int ss = (int) sec_from_time(t);
	char zone[16];
	format_zone(zone, sizeof(zone), m);

	char buf[128];
	switch (fmt)
	{
		case FMT_FULL:
			snprintf(buf, sizeof(buf), "%s %s %d %02d:%02d:%02d %s %.0f",
			         DAY_NAMES[wd], MONTH_NAMES[mo], d, hh, mi, ss, zone, y);
			break;
		case FMT_UTC:
			snprintf(buf, sizeof(buf), "%s %s %d %02d:%02d:%02d %.0f UTC",
			         DAY_NAMES[wd], MONTH_NAMES[mo], d, hh, mi, ss, y);
			break;
		case FMT_LOCALE:
			snprintf(buf, sizeof(buf), "%s %s %d %.0f %02d:%02d:%02d",
			         DAY_NAMES[wd], MONTH_NAMES[mo], d, y, hh, mi, ss);
			break;
		case FMT_DATE:
			snprintf(buf, sizeof(buf), "%s %s %d %.0f",
			         DAY_NAMES[wd], MONTH_NAMES[mo], d, y);
			break;
		case FMT_TIME:
			snprintf(buf, sizeof(buf), "%02d:%02d:%02d %s", hh, mi, ss, zone);
			break;
		case FMT_LOCALE_TIME:
			snprintf(buf, sizeof(buf), "%02d:%02d:%02d", hh, mi, ss);
			break;
	}
	return avm2_string(avm2_string_from_literal(ctx, buf));
}

const Avm2String* avm2_date_full_string(Avm2Context* ctx, Avm2Value v)
{
	Avm2Activation act;
	memset(&act, 0, sizeof(act));
	act.ctx = ctx;
	act.this_val = v;
	return format_date(&act, FMT_FULL).u.str;
}

#define DATE_FORMATTER(fn_name, fmt)                                           \
	static Avm2Value fn_name(Avm2Activation* act)                              \
	{                                                                          \
		return format_date(act, fmt);                                          \
	}

DATE_FORMATTER(date_to_string,             FMT_FULL)
DATE_FORMATTER(date_to_utc_string,         FMT_UTC)
DATE_FORMATTER(date_to_locale_string,      FMT_LOCALE)
DATE_FORMATTER(date_to_date_string,        FMT_DATE)
DATE_FORMATTER(date_to_time_string,        FMT_TIME)
DATE_FORMATTER(date_to_locale_time_string, FMT_LOCALE_TIME)

static Avm2Value date_value_of(Avm2Activation* act)
{
	return avm2_number(this_millis(act));
}

// ---------------------------------------------------------------------------
// Date.parse — Flash's character scanner
// ---------------------------------------------------------------------------
//
// Not the ECMA-262 format. The string is read left to right as words and
// numbers, and what a number means depends on the separator before it, the
// separator after it and the fields already set. Whitespace and commas only
// separate; '/', ':', '+' and '-' are remembered until the next number or word,
// so "GMT + 5" is still an offset. Pinned by the FP32 goldens of
// avm2/date_parse_formats and avm2/date_parse:
//
//  * words match exactly, and any other word is an error. A weekday is
//    ignored, a month name overwrites an earlier one ("Sat Jan Oct 30 77" is
//    October), AM/PM applies to the hour read so far, UTC is a zero offset, and GMT
//    does nothing by itself.
//  * a number after '+' or '-' is the zone offset, hours when below 24 and
//    HHMM otherwise; only a zero offset may be replaced.
//  * a number of 70 or more is the year, wherever it stands.
//  * a number followed by '/' is the month, then the day; by ':' the hour,
//    then the minute.
//  * any other number is the first missing one of: minute (once there is an
//    hour), second (after ':'), year (after '/', once month and day are set),
//    day of the month.
//  * a year below 100 is 19xx, so "04/18/06" is 1906.
//
// Year, month and day must all end up set. Out-of-range fields normalise.

static int month_index(const char* s, size_t len)
{
	if (len != 3) return -1;
	for (int i = 0; i < 12; i++)
	{
		if (memcmp(s, MONTH_NAMES[i], 3) == 0) return i;
	}
	return -1;
}

static int is_day_name(const char* s, size_t len)
{
	if (len != 3) return 0;
	for (int i = 0; i < 7; i++)
	{
		if (memcmp(s, DAY_NAMES[i], 3) == 0) return 1;
	}
	return 0;
}

static int date_is_separator(char c)
{
	return (unsigned char) c <= ' ' || c == ',' || c == '/' || c == ':'
	       || c == '+' || c == '-';
}

static double parse_full_date(const char* s, size_t slen)
{
	// Negative = not set yet.
	double year = -1, month = -1, day = -1, hour = -1, minute = -1, second = -1;
	int has_zone = 0;
	double zone_min = 0.0;  // minutes east of UTC
	char prev = 0;          // last of '/' ':' '+' '-' not yet used

	size_t i = 0;
	while (i < slen)
	{
		char c = s[i];
		if ((unsigned char) c <= ' ' || c == ',')
		{
			i++;
			continue;
		}
		if (c == '/' || c == ':' || c == '+' || c == '-')
		{
			prev = c;
			i++;
			continue;
		}
		if (c < '0' || c > '9')
		{
			size_t start = i;
			while (i < slen && !date_is_separator(s[i])
			       && !(s[i] >= '0' && s[i] <= '9')) i++;
			const char* w = s + start;
			size_t len = i - start;
			prev = 0;
			if (is_day_name(w, len)) continue;
			if (month_index(w, len) >= 0)
			{
				month = (double) month_index(w, len);
			}
			else if (len == 2 && (memcmp(w, "AM", 2) == 0
			                      || memcmp(w, "PM", 2) == 0))
			{
				if (hour < 0 || hour > 12) return NAN;
				if (hour == 12) hour = 0;
				if (w[0] == 'P') hour += 12;
			}
			else if (len == 3 && memcmp(w, "GMT", 3) == 0)
			{
				// Only introduces an offset: "Apr 12 2006 GMT" is local time.
			}
			else if (len == 3 && memcmp(w, "UTC", 3) == 0)
			{
				has_zone = 1;
				zone_min = 0.0;
			}
			else
			{
				return NAN;
			}
			continue;
		}

		double n = 0;
		while (i < slen && s[i] >= '0' && s[i] <= '9')
		{
			n = n * 10.0 + (double) (s[i] - '0');
			i++;
		}
		char next = i < slen ? s[i] : ' ';
		if (!date_is_separator(next) || next == '+') return NAN;

		if (prev == '+' || prev == '-')
		{
			if (has_zone && zone_min != 0.0) return NAN;
			double off = n < 24 ? n * 60.0
			                    : fmod(n, 100.0) + floor(n / 100.0) * 60.0;
			zone_min = prev == '-' ? -off : off;
			has_zone = 1;
		}
		else if (n >= 70)
		{
			if (year >= 0) return NAN;
			year = n;
		}
		else if (next == '/')
		{
			// "00/.." leaves the month at -1, i.e. still unset.
			if (month < 0) month = n - 1;
			else if (day < 0) day = n;
			else return NAN;
		}
		else if (next == ':')
		{
			if (hour < 0) hour = n;
			else if (minute < 0) minute = n;
			else return NAN;
		}
		else if (hour >= 0 && minute < 0)
		{
			minute = n;
		}
		else if (prev == ':')
		{
			if (minute < 0 || second >= 0) return NAN;
			second = n;
		}
		else if (prev == '/' && month >= 0 && day >= 0 && year < 0)
		{
			year = n;
		}
		else if (day < 0)
		{
			day = n;
		}
		else
		{
			return NAN;
		}
		prev = 0;
	}

	if (year < 0 || month < 0 || day < 0) return NAN;
	if (year < 100) year += 1900;
	double t = make_date(make_day(year, month, day),
	                     make_time(hour < 0 ? 0 : hour, minute < 0 ? 0 : minute,
	                               second < 0 ? 0 : second, 0.0));
	if (has_zone) t -= zone_min * MS_PER_MINUTE;
	else t = utc_time(t);
	return time_clip(t);
}

static Avm2Value date_parse(Avm2Activation* act)
{
	if (act->argc == 0) return avm2_number(NAN);
	const Avm2String* s = avm2_coerce_to_string(act->ctx, act->args[0]);
	if (s == NULL) return avm2_number(NAN);
	return avm2_number(parse_full_date(s->utf8, s->len));
}

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------

static double current_millis(void)
{
	return (double) (MOCK_DATE_TIME);
}

// ECMA-262 §15.9.3.1 step 9: a year in [0, 99] means 19xx.
static double apply_1900_window(double y)
{
	double yi = to_integer(y);
	if (!isnan(yi) && yi >= 0.0 && yi <= 99.0) return 1900.0 + yi;
	return y;
}

// Shared by the 2-to-7-argument constructor and Date.UTC: the only
// difference is whether the assembled fields are read as local or UTC.
static double components_to_millis(Avm2Activation* act, int utc)
{
	double year = apply_1900_window(arg_num(act, 0));
	double month = arg_num(act, 1);
	double date = act->argc > 2 ? arg_num(act, 2) : 1.0;
	double hours = act->argc > 3 ? arg_num(act, 3) : 0.0;
	double minutes = act->argc > 4 ? arg_num(act, 4) : 0.0;
	double seconds = act->argc > 5 ? arg_num(act, 5) : 0.0;
	double millis = act->argc > 6 ? arg_num(act, 6) : 0.0;
	// Surplus arguments still coerce (side-effect parity).
	for (uint32_t i = 7; i < act->argc; i++) (void) arg_num(act, i);

	double t = make_date(make_day(year, month, date),
	                     make_time(hours, minutes, seconds, millis));
	if (!utc) t = utc_time(t);
	return time_clip(t);
}

static void date_native_init(Avm2Context* ctx, Avm2Object* obj)
{
	(void) ctx;
	((Avm2DateExt*) obj->native_ext)->millis = current_millis();
}

static Avm2Value date_init(Avm2Activation* act)
{
	Avm2DateExt* ext = avm2_date_ext_of(act->this_val);
	if (ext == NULL) return avm2_undefined();

	if (act->argc == 0)
	{
		ext->millis = current_millis();
	}
	else if (act->argc == 1)
	{
		// Flash tests the RAW argument for String-ness, not its primitive:
		// `new Date({valueOf: function(){ return "Tue Feb 1 2005" }})` is NaN,
		// not a parsed date (pinned by the avm2 suite's `date` test).
		if (act->args[0].kind == AVM2_VALUE_STRING)
		{
			const Avm2String* s = act->args[0].u.str;
			ext->millis = s != NULL ? parse_full_date(s->utf8, s->len) : NAN;
		}
		else
		{
			ext->millis = time_clip(avm2_coerce_to_number(act->ctx,
			                                              act->args[0]));
		}
	}
	else
	{
		ext->millis = components_to_millis(act, 0);
	}
	return avm2_undefined();
}

// §15.9.2.1: `Date(...)` as a plain call ignores its arguments entirely and
// returns the current time as a string.
static Avm2Value date_class_call(Avm2Context* ctx, Avm2Class* cls,
                                 const Avm2Value* args, uint32_t argc)
{
	(void) cls;
	(void) args;
	(void) argc;
	Avm2Value now = avm2_class_construct(ctx, ctx->builtins.date_class, NULL, 0);
	Avm2Activation fake;
	memset(&fake, 0, sizeof(fake));
	fake.ctx = ctx;
	fake.this_val = now;
	return date_to_string(&fake);
}

static Avm2Value date_utc_static(Avm2Activation* act)
{
	return avm2_number(components_to_millis(act, 1));
}

// ---------------------------------------------------------------------------
// Registration
// ---------------------------------------------------------------------------

// name, native fn, prototype arity (from the corpus — see header note 2).
typedef struct
{
	const char* name;
	Avm2MethodFn fn;
	uint32_t arity;
} DateMethod;

static const DateMethod DATE_METHODS[] = {
	{ "getTime",              date_get_time,              0 },
	{ "getFullYear",          date_get_full_year,         0 },
	{ "getMonth",             date_get_month,             0 },
	{ "getDate",              date_get_date,              0 },
	{ "getDay",               date_get_day,               0 },
	{ "getHours",             date_get_hours,             0 },
	{ "getMinutes",           date_get_minutes,           0 },
	{ "getSeconds",           date_get_seconds,           0 },
	{ "getMilliseconds",      date_get_milliseconds,      0 },
	{ "getUTCFullYear",       date_get_utc_full_year,     0 },
	{ "getUTCMonth",          date_get_utc_month,         0 },
	{ "getUTCDate",           date_get_utc_date,          0 },
	{ "getUTCDay",            date_get_utc_day,           0 },
	{ "getUTCHours",          date_get_utc_hours,         0 },
	{ "getUTCMinutes",        date_get_utc_minutes,       0 },
	{ "getUTCSeconds",        date_get_utc_seconds,       0 },
	{ "getUTCMilliseconds",   date_get_utc_milliseconds,  0 },
	{ "getTimezoneOffset",    date_get_timezone_offset,   0 },
	{ "setTime",              date_set_time,              1 },
	{ "setFullYear",          date_set_full_year,         3 },
	{ "setMonth",             date_set_month,             2 },
	{ "setDate",              date_set_date,              1 },
	{ "setHours",             date_set_hours,             4 },
	{ "setMinutes",           date_set_minutes,           3 },
	{ "setSeconds",           date_set_seconds,           2 },
	{ "setMilliseconds",      date_set_milliseconds,      1 },
	{ "setUTCFullYear",       date_set_utc_full_year,     3 },
	{ "setUTCMonth",          date_set_utc_month,         2 },
	{ "setUTCDate",           date_set_utc_date,          1 },
	{ "setUTCHours",          date_set_utc_hours,         4 },
	{ "setUTCMinutes",        date_set_utc_minutes,       3 },
	{ "setUTCSeconds",        date_set_utc_seconds,       2 },
	{ "setUTCMilliseconds",   date_set_utc_milliseconds,  1 },
	{ "toString",             date_to_string,             0 },
	{ "toDateString",         date_to_date_string,        0 },
	{ "toTimeString",         date_to_time_string,        0 },
	{ "toLocaleString",       date_to_locale_string,      0 },
	{ "toLocaleDateString",   date_to_date_string,        0 },
	{ "toLocaleTimeString",   date_to_locale_time_string, 0 },
	{ "toUTCString",          date_to_utc_string,         0 },
	{ "valueOf",              date_value_of,              0 },
};

// The AS3 accessor properties (Date.as): every one forwards to the method of
// the same meaning. `timezoneOffset`, `day` and `dayUTC` are read-only.
typedef struct
{
	const char* name;
	Avm2MethodFn getter;
	Avm2MethodFn setter;
} DateAccessor;

static const DateAccessor DATE_ACCESSORS[] = {
	{ "fullYear",         date_get_full_year,        date_set_full_year },
	{ "month",            date_get_month,            date_set_month },
	{ "date",             date_get_date,             date_set_date },
	{ "hours",            date_get_hours,            date_set_hours },
	{ "minutes",          date_get_minutes,          date_set_minutes },
	{ "seconds",          date_get_seconds,          date_set_seconds },
	{ "milliseconds",     date_get_milliseconds,     date_set_milliseconds },
	{ "fullYearUTC",      date_get_utc_full_year,    date_set_utc_full_year },
	{ "monthUTC",         date_get_utc_month,        date_set_utc_month },
	{ "dateUTC",          date_get_utc_date,         date_set_utc_date },
	{ "hoursUTC",         date_get_utc_hours,        date_set_utc_hours },
	{ "minutesUTC",       date_get_utc_minutes,      date_set_utc_minutes },
	{ "secondsUTC",       date_get_utc_seconds,      date_set_utc_seconds },
	{ "millisecondsUTC",  date_get_utc_milliseconds, date_set_utc_milliseconds },
	{ "time",             date_get_time,             date_set_time },
	{ "timezoneOffset",   date_get_timezone_offset,  NULL },
	{ "day",              date_get_day,              NULL },
	{ "dayUTC",           date_get_utc_day,          NULL },
};

void avm2_register_date(Avm2Context* ctx)
{
	Avm2Class* date = ctx->builtins.date_class;
	if (date == NULL) return;

	date->native_ext_size = sizeof(Avm2DateExt);
	date->native_init = date_native_init;
	date->native_call = date_class_call;
	date->instance_init.fn = date_init;
	date->instance_init.debug_name = "Date";

	for (size_t i = 0; i < sizeof(DATE_METHODS) / sizeof(DATE_METHODS[0]); i++)
	{
		const DateMethod* m = &DATE_METHODS[i];
		avm2_builtin_add_method_n(ctx, date, m->name, m->fn, m->arity);
		if (strncmp(m->name, "set", 3) == 0)
		{
			// The AS3 trait's frame carries its namespace (avm2/date_invalid).
			static const char prefix[] = "http://adobe.com/AS3/2006/builtin::";
			size_t n = sizeof(prefix) + strlen(m->name);
			char* frame = avm2_alloc(ctx, n);
			snprintf(frame, n, "%s%s", prefix, m->name);
			avm2_builtin_set_debug_name(ctx, date, m->name, frame);
		}
		avm2_proto_add_function_n(ctx, date->prototype_obj, m->name, m->fn,
		                          m->arity);
	}
	for (size_t i = 0;
	     i < sizeof(DATE_ACCESSORS) / sizeof(DATE_ACCESSORS[0]); i++)
	{
		const DateAccessor* a = &DATE_ACCESSORS[i];
		avm2_builtin_add_getset(ctx, date, a->name, a->getter, a->setter);
	}

	// toJSON is prototype-only (Date.as declares no AS3::toJSON) and takes
	// the key argument JSON.stringify passes, which it ignores.
	avm2_proto_add_function_n(ctx, date->prototype_obj, "toJSON",
	                          date_to_string, 1);

	// Date.prototype is a Date instance in avmplus (its time value is NaN), so
	// a write to one of Date's method names resolves the ivtable trait and
	// throws #1037 -- which is the whole of ecma3/Date/e15_9_5. Unlike Array
	// and Boolean, Date's ES3 methods really are public traits there.
	Avm2Object* proto = date->prototype_obj;
	proto->cls = date;
	Avm2DateExt* proto_ext = avm2_alloc(ctx, sizeof(Avm2DateExt));
	proto_ext->millis = NAN;
	proto->native_ext = proto_ext;

	avm2_builtin_add_static_method(ctx, date, "parse", date_parse);
	avm2_builtin_add_static_method(ctx, date, "UTC", date_utc_static);
}
