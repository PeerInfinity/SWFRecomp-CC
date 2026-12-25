#pragma once
// The paths of a DefineMorphShape at one ratio, for the scans of render_webgpu.c.
// `rows` is the character's part of path_data: commands as for a plain shape, each
// point and each line width followed by {9, end value} (SWFRecomp/src/swf.cpp).
// The results are plain contour lists that begin with a MoveTo, as the drawing API
// hands them over.
#include <stdlib.h>
#include <string.h>
#include <morph_lerp.h>

typedef struct { float (*v)[3]; unsigned n; } MorphPath;
typedef struct { unsigned from, to; int back, used; } MorphPiece;   // rows of the scratch list

static void morph_path_put(MorphPath* p, float cmd, const float* at)
{
	p->v[p->n][0] = cmd; p->v[p->n][1] = at[0]; p->v[p->n][2] = at[1];
	p->n++;
}

// The edges that `id` paints, cut at each style change: every piece is a MoveTo and
// the edges after it. `stroke`: id is a line style, else a fill style, and
// `back` says that the fill is on the FillStyle0 side only.
static unsigned morph_pieces(const float (*rows)[3], unsigned n, int stroke, int id, unsigned ratio,
                             MorphPath* out, MorphPiece* piece)
{
	int f0 = 0, f1 = 0, line = 0, open = 0;
	unsigned pieces = 0;
	float pen[2] = { 0.0f, 0.0f };
	for (unsigned i = 0; i < n; i++)
	{
		const float cmd = rows[i][0];
		if (cmd == 0.0f) break;
		if (cmd == 1.0f) { f0 = (int) rows[i][1]; f1 = (int) rows[i][2]; if (!stroke) open = 0; continue; }
		if (cmd == 1.5f) { line = (int) rows[i][1]; if (stroke) open = 0; continue; }
		if (cmd == 9.0f) continue;
		const float* e = i + 1 < n && rows[i + 1][0] == 9.0f ? rows[i + 1] : rows[i];
		const float at[2] = { (float) morph_lerp(rows[i][1], e[1], ratio), (float) morph_lerp(rows[i][2], e[2], ratio) };
		if (cmd != 5.0f && (stroke ? line == id : (f0 == id) != (f1 == id)))
		{
			if (!open)
			{
				piece[pieces].from = out->n;
				piece[pieces].back = !stroke && f0 == id;
				piece[pieces].used = 0;
				pieces++;
				morph_path_put(out, 5.0f, pen);
				open = 1;
			}
			morph_path_put(out, cmd, at);
			piece[pieces - 1].to = out->n;
		}
		if (cmd == 5.0f) open = 0;
		if (cmd != 3.0f) { pen[0] = at[0]; pen[1] = at[1]; }
	}
	return pieces;
}

// Appends the edges of a piece; `turn` walks it from its last point to its first.
static void morph_piece_edges(const MorphPath* from, const MorphPiece* p, int turn, MorphPath* out)
{
	if (!turn)
	{
		for (unsigned i = p->from + 1; i < p->to; i++) morph_path_put(out, from->v[i][0], &from->v[i][1]);
		return;
	}
	for (unsigned i = p->to - 1; i > p->from; i--)
	{
		// from->v[i] ends an edge; its start is the row before the edge.
		const int curve = from->v[i][0] == 4.0f;
		if (curve) { i--; morph_path_put(out, 3.0f, &from->v[i][1]); }
		morph_path_put(out, curve ? 4.0f : 2.0f, &from->v[i - 1][1]);
	}
}

static int morph_same(const float* a, const float* b) { return a[0] == b[0] && a[1] == b[1]; }

// A fill: its pieces joined to closed contours, all with the fill on one side.
static void morph_fill_contours(const MorphPath* from, MorphPiece* piece, unsigned pieces, MorphPath* out)
{
	int mixed = 0;
	for (unsigned i = 1; i < pieces; i++) mixed |= piece[i].back != piece[0].back;
	for (unsigned i = 0; i < pieces; i++)
	{
		if (piece[i].used) continue;
		unsigned k = i;
		const float* start = NULL;
		do
		{
			const int turn = mixed && piece[k].back;
			const float* a = &from->v[turn ? piece[k].to - 1 : piece[k].from][1];
			const float* b = &from->v[turn ? piece[k].from : piece[k].to - 1][1];
			if (start == NULL) { start = a; morph_path_put(out, 5.0f, a); }
			morph_piece_edges(from, &piece[k], turn, out);
			piece[k].used = 1;
			if (morph_same(b, start)) break;
			unsigned j = i + 1;
			for (; j < pieces; j++)
			{
				if (piece[j].used) continue;
				const int t = mixed && piece[j].back;
				if (morph_same(&from->v[t ? piece[j].to - 1 : piece[j].from][1], b)) break;
			}
			k = j;
		} while (k < pieces);
	}
}

// A stroke: a piece that goes on where the last one ended belongs to its contour,
// unless that one is closed.
static void morph_stroke_contours(const MorphPath* from, const MorphPiece* piece, unsigned pieces, MorphPath* out)
{
	const float* start = NULL; const float* end = NULL;
	for (unsigned i = 0; i < pieces; i++)
	{
		const float* a = &from->v[piece[i].from][1];
		if (start == NULL || !morph_same(a, end) || morph_same(start, end)) { start = a; morph_path_put(out, 5.0f, a); }
		morph_piece_edges(from, &piece[i], 0, out);
		end = &from->v[piece[i].to - 1][1];
	}
}

// The path of one fill or line style. 0 = no memory. The caller frees out->v.
static int morph_run_path(const float (*rows)[3], unsigned n, int stroke, int id, unsigned ratio, MorphPath* out)
{
	MorphPath cut = { malloc((2 * (size_t) n + 2) * sizeof(*cut.v)), 0 };
	MorphPiece* piece = malloc(((size_t) n + 1) * sizeof(*piece));
	out->v = malloc((2 * (size_t) n + 2) * sizeof(*out->v));
	out->n = 0;
	const int ok = cut.v != NULL && piece != NULL && out->v != NULL;
	if (ok)
	{
		const unsigned pieces = morph_pieces(rows, n, stroke, id, ratio, &cut, piece);
		if (stroke) morph_stroke_contours(&cut, piece, pieces, out);
		else morph_fill_contours(&cut, piece, pieces, out);
	}
	else { free(out->v); out->v = NULL; }
	free(cut.v);
	free(piece);
	return ok;
}

// A matrix a, b, c, d (16.16), tx, ty of morph_paint_data.
static void morph_matrix(const int* start, const int* end, unsigned ratio, double m[6])
{
	for (int i = 0; i < 6; i++) m[i] = morph_lerp(start[i], end[i], ratio) / (i < 4 ? 65536.0 : 1.0);
}

static void morph_color(int start, int end, unsigned ratio, unsigned char out[4])
{
	for (int i = 0; i < 4; i++)
		out[i] = (unsigned char) morph_lerp(((unsigned) start >> (8 * i)) & 0xFFu, ((unsigned) end >> (8 * i)) & 0xFFu, ratio);
}
