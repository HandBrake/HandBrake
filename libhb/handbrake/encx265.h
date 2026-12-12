/* encx265.h

   Copyright (c) 2003-2026 HandBrake Team
   This file is part of the HandBrake source code
   Homepage: <http://handbrake.fr/>.
   It may be used under the terms of the GNU General Public License v2.
   For full terms see the file COPYING file or visit http://www.gnu.org/licenses/gpl-2.0.html
 */

#ifndef HANDBRAKE_ENCX265_H
#define HANDBRAKE_ENCX265_H

#include "handbrake/h265_common.h"

int hb_x265_is_encoder_available(int bit_depth);
const char * const * hb_x265_preset_get_names(void);

#endif // HANDBRAKE_ENCX265_H
