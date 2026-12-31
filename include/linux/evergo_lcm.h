/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Which panel module the bootloader found on this unit.
 *
 * The evergo board ships with two interchangeable modules wired to the same
 * DSI and touch controller:
 *
 *     k16a_36_02_0a_vdo   Tianma,  needs novatek_ts_fw.bin
 *     k16a_42_02_0b_vdo   CSOT,    needs novatek_ts_ct_fw.bin
 *
 * Running the wrong touch blob does not fail loudly; the controller boots and
 * reports touches, but the geometry is shifted -- on a CSOT unit the Tianma
 * blob moves every button of the right-hand PIN column up by one row, and on a
 * Tianma unit the CSOT blob leaves a dead strip along the right edge.
 *
 * The value cannot be hardcoded in the DTS: it is a property of the unit in
 * hand.  LK probes the candidate modules and puts the name into its /chosen
 * atag,videolfb; UEFI copies it to /chosen/evergo,lcm of the external DTB and
 * setup.c reads it from there into this variable.
 */
#ifndef _LINUX_EVERGO_LCM_H
#define _LINUX_EVERGO_LCM_H

enum evergo_lcm_id {
	EVERGO_LCM_UNKNOWN = 0,
	EVERGO_LCM_TIANMA,	/* k16a_36_02_0a_vdo */
	EVERGO_LCM_CSOT,	/* k16a_42_02_0b_vdo */
};

extern enum evergo_lcm_id evergo_lcm;

#endif /* _LINUX_EVERGO_LCM_H */
