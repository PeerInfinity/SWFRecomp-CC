#pragma once

// Display-object transforms in 16.16 fixed point, the way Flash Player 32
// stores them. Shared by AVM1 (action.c) and AVM2 (avm2_display.c).
//
// Setting a scale or the rotation rewrites a, b, c and d from the scale,
// rotation and skew: the inputs are truncated to 16.16, one that is out of
// range becomes the most negative value, the sine comes from a table and the
// products are rounded. Goldens (all equal to FP32): avm1/rotation_table,
// avm2/displayobject_scale_fixed_point, avm2/displayobject_rotation_fixed_point.
// Algorithm: Ruffle core/src/display_object.rs update_matrix_from_scale_rotation
// and core/src/math_tables.rs. Inversion: Ruffle render/src/matrix.rs.

#include <float.h>
#include <math.h>
#include <stdint.h>

#define FIXED16_ONE_DEGREE 65536LL
#define FIXED16_SIN_STEP   (FIXED16_ONE_DEGREE / 4)
#define FIXED16_QUADRANT   (90 * FIXED16_ONE_DEGREE)

// floor(sin * 2^31) every 0.25 degrees from 0 to 90.
static const uint32_t fixed16_sin_table[361] = {
	0x00000000u, 0x008EFA17u, 0x011DF37Cu, 0x01ACEB7Cu, 0x023BE165u, 0x02CAD484u, 0x0359C428u, 0x03E8AF9Du,
	0x04779632u, 0x05067734u, 0x059551F1u, 0x062425B6u, 0x06B2F1D2u, 0x0741B592u, 0x07D07044u, 0x085F2136u,
	0x08EDC7B6u, 0x097C6312u, 0x0A0AF299u, 0x0A997597u, 0x0B27EB5Cu, 0x0BB65335u, 0x0C44AC72u, 0x0CD2F660u,
	0x0D61304Du, 0x0DEF5989u, 0x0E7D7162u, 0x0F0B7727u, 0x0F996A26u, 0x102749AEu, 0x10B5150Fu, 0x1142CB97u,
	0x11D06C96u, 0x125DF75Bu, 0x12EB6B35u, 0x1378C774u, 0x14060B67u, 0x1493365Fu, 0x152047AAu, 0x15AD3E9Au,
	0x163A1A7Eu, 0x16C6DAA6u, 0x17537E63u, 0x17E00505u, 0x186C6DDDu, 0x18F8B83Cu, 0x1984E373u, 0x1A10EED2u,
	0x1A9CD9ACu, 0x1B28A351u, 0x1BB44B13u, 0x1C3FD044u, 0x1CCB3236u, 0x1D56703Bu, 0x1DE189A5u, 0x1E6C7DC7u,
	0x1EF74BF2u, 0x1F81F37Bu, 0x200C73B4u, 0x2096CBF0u, 0x2120FB83u, 0x21AB01BFu, 0x2234DDFAu, 0x22BE8F87u,
	0x234815BAu, 0x23D16FE7u, 0x245A9D64u, 0x24E39D85u, 0x256C6F9Fu, 0x25F51307u, 0x267D8713u, 0x2705CB19u,
	0x278DDE6Eu, 0x2815C069u, 0x289D7061u, 0x2924EDABu, 0x29AC37A0u, 0x2A334D95u, 0x2ABA2EE3u, 0x2B40DAE2u,
	0x2BC750E9u, 0x2C4D9050u, 0x2CD39870u, 0x2D5968A2u, 0x2DDF003Fu, 0x2E645EA0u, 0x2EE9831Fu, 0x2F6E6D15u,
	0x2FF31BDDu, 0x30778ED2u, 0x30FBC54Du, 0x317FBEAAu, 0x32037A45u, 0x3286F778u, 0x330A35A1u, 0x338D341Au,
	0x340FF242u, 0x34926F73u, 0x3514AB0Du, 0x3596A46Cu, 0x36185AEEu, 0x3699CDF1u, 0x371AFCD4u, 0x379BE6F6u,
	0x381C8BB5u, 0x389CEA71u, 0x391D028Bu, 0x399CD362u, 0x3A1C5C56u, 0x3A9B9CC9u, 0x3B1A941Cu, 0x3B9941B0u,
	0x3C17A4E8u, 0x3C95BD25u, 0x3D1389CBu, 0x3D910A3Cu, 0x3E0E3DDBu, 0x3E8B240Eu, 0x3F07BC37u, 0x3F8405BBu,
	0x3FFFFFFFu, 0x407BAA69u, 0x40F7045Fu, 0x41720D45u, 0x41ECC483u, 0x42672980u, 0x42E13BA3u, 0x435AFA54u,
	0x43D464FAu, 0x444D7AFFu, 0x44C63BCBu, 0x453EA6C7u, 0x45B6BB5Du, 0x462E78F8u, 0x46A5DF02u, 0x471CECE6u,
	0x4793A210u, 0x4809FDEBu, 0x487FFFE3u, 0x48F5A767u, 0x496AF3E1u, 0x49DFE4C2u, 0x4A547975u, 0x4AC8B16Bu,
	0x4B3C8C11u, 0x4BB008D8u, 0x4C232730u, 0x4C95E687u, 0x4D084651u, 0x4D7A45FDu, 0x4DEBE4FEu, 0x4E5D22C5u,
	0x4ECDFEC6u, 0x4F3E7874u, 0x4FAE8F42u, 0x501E42A5u, 0x508D9211u, 0x50FC7CFBu, 0x516B02D8u, 0x51D92320u,
	0x5246DD48u, 0x52B430C8u, 0x53211D18u, 0x538DA1AEu, 0x53F9BE04u, 0x54657194u, 0x54D0BBD6u, 0x553B9C45u,
	0x55A6125Bu, 0x56101D94u, 0x5679BD6Bu, 0x56E2F15Du, 0x574BB8E6u, 0x57B41383u, 0x581C00B3u, 0x58837FF3u,
	0x58EA90C3u, 0x595132A2u, 0x59B7650Fu, 0x5A1D278Cu, 0x5A827999u, 0x5AE75AB9u, 0x5B4BCA6Cu, 0x5BAFC836u,
	0x5C13539Au, 0x5C766C1Cu, 0x5CD91140u, 0x5D3B428Bu, 0x5D9CFF83u, 0x5DFE47ADu, 0x5E5F1A90u, 0x5EBF77B4u,
	0x5F1F5EA0u, 0x5F7ECEDDu, 0x5FDDC7F3u, 0x603C496Cu, 0x609A52D2u, 0x60F7E3B0u, 0x6154FB90u, 0x61B19A00u,
	0x620DBE8Bu, 0x626968BEu, 0x62C49827u, 0x631F4C54u, 0x637984D4u, 0x63D34136u, 0x642C810Bu, 0x648543E3u,
	0x64DD894Fu, 0x653550E2u, 0x658C9A2Du, 0x65E364C4u, 0x6639B03Au, 0x668F7C24u, 0x66E4C817u, 0x673993A8u,
	0x678DDE6Eu, 0x67E1A7FFu, 0x6834EFF3u, 0x6887B5E1u, 0x68D9F964u, 0x692BBA13u, 0x697CF789u, 0x69CDB161u,
	0x6A1DE736u, 0x6A6D98A4u, 0x6ABCC547u, 0x6B0B6CBCu, 0x6B598EA2u, 0x6BA72A97u, 0x6BF4403Au, 0x6C40CF2Bu,
	0x6C8CD70Bu, 0x6CD8577Au, 0x6D23501Au, 0x6D6DC08Eu, 0x6DB7A879u, 0x6E01077Fu, 0x6E49DD44u, 0x6E92296Du,
	0x6ED9EBA1u, 0x6F212385u, 0x6F67D0C0u, 0x6FADF2FCu, 0x6FF389DFu, 0x70389513u, 0x707D1443u, 0x70C10717u,
	0x71046D3Du, 0x71474660u, 0x7189922Bu, 0x71CB504Eu, 0x720C8074u, 0x724D224Eu, 0x728D358Bu, 0x72CCB9DAu,
	0x730BAEEDu, 0x734A1474u, 0x7387EA23u, 0x73C52FABu, 0x7401E4C0u, 0x743E0917u, 0x74799C65u, 0x74B49E5Fu,
	0x74EF0EBBu, 0x7528ED32u, 0x75623979u, 0x759AF34Bu, 0x75D31A60u, 0x760AAE72u, 0x7641AF3Cu, 0x76781C79u,
	0x76ADF5E6u, 0x76E33B3Eu, 0x7717EC41u, 0x774C08ABu, 0x777F903Bu, 0x77B282B3u, 0x77E4DFD1u, 0x7816A758u,
	0x7847D909u, 0x787874A6u, 0x78A879F4u, 0x78D7E8B5u, 0x7906C0AFu, 0x793501A8u, 0x7962AB66u, 0x798FBDB0u,
	0x79BC384Du, 0x79E81B06u, 0x7A1365A4u, 0x7A3E17F2u, 0x7A6831B9u, 0x7A91B2C7u, 0x7ABA9AE6u, 0x7AE2E9E3u,
	0x7B0A9F8Du, 0x7B31BBB2u, 0x7B583E20u, 0x7B7E26A9u, 0x7BA3751Du, 0x7BC8294Cu, 0x7BEC430Au, 0x7C0FC229u,
	0x7C32A67Du, 0x7C54EFDBu, 0x7C769E17u, 0x7C97B108u, 0x7CB82885u, 0x7CD80464u, 0x7CF7447Eu, 0x7D15E8ADu,
	0x7D33F0C9u, 0x7D515CAEu, 0x7D6E2C37u, 0x7D8A5F3Fu, 0x7DA5F5A4u, 0x7DC0EF44u, 0x7DDB4BFBu, 0x7DF50BABu,
	0x7E0E2E32u, 0x7E26B371u, 0x7E3E9B49u, 0x7E55E59Du, 0x7E6C9250u, 0x7E82A146u, 0x7E981262u, 0x7EACE58Au,
	0x7EC11AA4u, 0x7ED4B197u, 0x7EE7AA4Bu, 0x7EFA04A8u, 0x7F0BC096u, 0x7F1CDE00u, 0x7F2D5CD1u, 0x7F3D3CF3u,
	0x7F4C7E53u, 0x7F5B20DFu, 0x7F692483u, 0x7F76892Eu, 0x7F834ED0u, 0x7F8F7558u, 0x7F9AFCB8u, 0x7FA5E4E1u,
	0x7FB02DC5u, 0x7FB9D758u, 0x7FC2E18Eu, 0x7FCB4C5Au, 0x7FD317B4u, 0x7FDA4390u, 0x7FE0CFE7u, 0x7FE6BCAFu,
	0x7FEC09E2u, 0x7FF0B779u, 0x7FF4C56Eu, 0x7FF833BDu, 0x7FFB025Fu, 0x7FFD3153u, 0x7FFEC096u, 0x7FFFB025u,
	0x80000000u,
};

// sin * 2^16 for an angle in 1/65536 degree, 0..90 degrees.
static inline int64_t fixed16_sin_first_quadrant(int64_t angle)
{
	int64_t i = angle / FIXED16_SIN_STEP;
	int64_t leftover = angle % FIXED16_SIN_STEP;
	int64_t cur = fixed16_sin_table[i];
	int64_t next = fixed16_sin_table[i < 360 ? i + 1 : 360];
	// Flash divides by a whole degree, not by the table step, so between two
	// entries it moves at most a quarter of the way.
	int64_t v = cur + ((next - cur) * leftover + FIXED16_ONE_DEGREE / 2)
	                  / FIXED16_ONE_DEGREE;
	return (v + (1 << 14)) >> 15;
}

static inline int32_t fixed16_sin(int64_t angle)
{
	angle %= 4 * FIXED16_QUADRANT;
	if (angle < 0) angle += 4 * FIXED16_QUADRANT;
	switch (angle / FIXED16_QUADRANT)
	{
		case 0:  return (int32_t) fixed16_sin_first_quadrant(angle);
		case 1:  return (int32_t) fixed16_sin_first_quadrant(2 * FIXED16_QUADRANT - angle);
		case 2:  return (int32_t) -fixed16_sin_first_quadrant(angle - 2 * FIXED16_QUADRANT);
		default: return (int32_t) -fixed16_sin_first_quadrant(4 * FIXED16_QUADRANT - angle);
	}
}

// Truncates; NaN is 0; out of range is the most negative value, even if positive.
static inline int32_t fixed16_from_double(double v)
{
	if (isnan(v)) return 0;
	if (fabs(v) >= 32768.0) return INT32_MIN;
	return (int32_t) (v * 65536.0);
}

// Rounds to nearest, ties upward. Only MIN * -1 overflows; it wraps to MIN.
static inline int32_t fixed16_mul_round(int32_t a, int32_t b)
{
	return (int32_t) (uint32_t) (((int64_t) a * b + 32768) >> 16);
}

// out = a, b, c, d. Scales are unit values (1 = 100%), skew is in radians.
static inline void fixed16_matrix_rebuild(double scale_x, double scale_y,
                                          double rotation_deg, double skew_rad,
                                          float out[4])
{
	int32_t rot  = fixed16_from_double(rotation_deg);
	int32_t skew = fixed16_from_double(skew_rad * (180.0 / 3.14159265358979323846));
	int32_t sx = fixed16_from_double(scale_x);
	int32_t sy = fixed16_from_double(scale_y);
	int32_t rot_y = (int32_t) ((uint32_t) rot + (uint32_t) skew);  // wraps, as in Flash
	int32_t c = fixed16_mul_round(fixed16_sin(rot_y), sy);
	out[0] = (float) fixed16_mul_round(fixed16_sin(rot + FIXED16_QUADRANT), sx) / 65536.0f;
	out[1] = (float) fixed16_mul_round(fixed16_sin(rot), sx) / 65536.0f;
	// Negated in 16.16, so -32768 stays -32768.
	out[2] = (float) (int32_t) (0u - (uint32_t) c) / 65536.0f;
	out[3] = (float) fixed16_mul_round(fixed16_sin(rot_y + FIXED16_QUADRANT), sy) / 65536.0f;
}

// Scale (unit), rotation (degrees) and skew (radians) read back from a matrix.
static inline void transform_decompose(double a, double b, double c, double d,
                                       double* scale_x, double* scale_y,
                                       double* rotation_deg, double* skew_rad)
{
	double rotation_x = atan2(b, a);
	double rotation_y = atan2(-c, d);
	*scale_x = sqrt(a * a + b * b);
	*scale_y = sqrt(c * c + d * d);
	*rotation_deg = rotation_x * (180.0 / 3.14159265358979323846);
	*skew_rad = rotation_y - rotation_x;
}

// Rounds half to even into whole twips; NaN and infinities are 0, out of range
// is INT32_MIN.
static inline int32_t transform_round_twips(float f)
{
	if (!isfinite(f)) return 0;
	if (f >= 2147483648.0f || f < -2147483648.0f) return INT32_MIN;
	return (int32_t) nearbyintf(f);
}

static inline int32_t transform_add_twips(int32_t a, int32_t b)
{
	return (int32_t) ((uint32_t) a + (uint32_t) b);  // wraps, as in Flash
}

// Inverts m = a, b, c, d and t = tx, ty (twips) in float32. Returns 0 and leaves
// the outputs alone when Flash refuses. There is no determinant cutoff: a pure
// scale inverts per axis and is refused only for a zero or subnormal scale, any
// other matrix only when its float32 determinant is exactly 0.
static inline int transform_invert(const float m[4], const int32_t t[2],
                                   float out[4], int32_t out_t[2])
{
	float a = m[0], b = m[1], c = m[2], d = m[3];
	float ia, ib, ic, id;
	if (b == 0.0f && c == 0.0f)
	{
		if (fabsf(a) < FLT_MIN || fabsf(d) < FLT_MIN) return 0;
		ia = 1.0f / a; ib = 0.0f; ic = 0.0f; id = 1.0f / d;
	}
	else
	{
		float ad = a * d, bc = b * c;
		float det = ad - bc;
		if (det == 0.0f) return 0;
		ia = d / det; ib = b / -det; ic = c / -det; id = a / det;
	}
	float tx = (float) t[0], ty = (float) t[1];
	out[0] = ia; out[1] = ib; out[2] = ic; out[3] = id;
	out_t[0] = transform_round_twips(-(ia * tx + ic * ty));
	out_t[1] = transform_round_twips(-(ib * tx + id * ty));
	return 1;
}
