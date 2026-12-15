/************************************************************************
 FAUST compiler
 Copyright (C) 2026 Faust contributors
 ---------------------------------------------------------------------
 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU Lesser General Public License as published by
 the Free Software Foundation; either version 2.1 of the License, or
 (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU Lesser General Public License for more details.

 You should have received a copy of the GNU Lesser General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 ************************************************************************/

#include "faust/dsp/libfaust-box-c.h"
#include "faust/dsp/libfaust-signal-c.h"

#include <stdio.h>

static int isConstant(Signal s, double expected)
{
    int    i = 0;
    double r = 0;
    return s && ((CisSigInt(s, &i) && i == expected) || (CisSigReal(s, &r) && r == expected));
}

int main(void)
{
    int failures = 0;
    createLibContext();

    // The public Signal API has no assertbounds constructor: the signal comes from the box of
    // the primitive, converted without the normal form (CboxesToSignals2)
    char error_msg[4096] = {0};
    int  inputs = 0, outputs = 0;
    Box  box = CDSPToBoxes("assertbounds", "process = assertbounds(0, 1, _);", 0, NULL, &inputs,
                           &outputs, error_msg);
    Signal* signals = box ? CboxesToSignals2(box, error_msg) : NULL;
    if (!signals || !signals[0]) {
        fprintf(stderr, "assertbounds: no signal: %s\n", error_msg);
        destroyLibContext();
        return 1;
    }

    Signal lo = NULL, hi = NULL, x = NULL;
    int    is_bounds = CisSigAssertBounds(signals[0], &lo, &hi, &x);
    int    index     = -1;
    int    is_input  = x && CisSigInput(x, &index);
    printf(
        "assertbounds: matches=%d expected=1, lo_is_0=%d expected=1, hi_is_1=%d expected=1, "
        "x_is_input=%d expected=1, index=%d expected=0\n",
        is_bounds, isConstant(lo, 0), isConstant(hi, 1), is_input, index);
    failures += !is_bounds || !isConstant(lo, 0) || !isConstant(hi, 1) || !is_input || index != 0;

    destroyLibContext();
    return failures ? 1 : 0;
}
