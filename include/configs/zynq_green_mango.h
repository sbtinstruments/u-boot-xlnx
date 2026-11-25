/* SPDX-License-Identifier:	GPL-2.0-or-later */
/*
 * (C) Copyright 2019 Frederik Peter Aalund <fpa@sbtinstruments.com>
 *
 * Configuration settings for the SBT Instruments Green Mango-based boards.
 * See zynq-common.h for Zynq common configs.
 *
 */

#ifndef __CONFIG_ZYNQ_GREEN_MANGO_H
#define __CONFIG_ZYNQ_GREEN_MANGO_H

#include <configs/zynq-common.h>

#define CONFIG_TFTP_PORT

/* Video */
#ifdef CONFIG_DM_VIDEO
#define CONFIG_BMP_16BPP
#endif

/* Override default environment */
#undef  CONFIG_EXTRA_ENV_SETTINGS
#define CONFIG_EXTRA_ENV_SETTINGS	\
	"active_system=0\0"	\
	"ethaddr=00:0a:35:00:01:22\0"	\
	"bootfile=uImage\0"	\
	"kernel_addr_r=0x2080000\0" \
	"ramdiskfile=uramdisk.image.gz\0"	\
	"ramdisk_addr_r=0x4000000\0"	\
	"bmp_addr_r=0x2000000\0" \
	"bmp_maxsize=0x400000\0" \
	"bootm_size=0x20000000\0"	\
	"dualcopy_mmcboot=echo Determine active system partition && " \
		"if test \"${active_system}\" -eq \"0\"; then " \
			"setenv determined_active_system 0; " \
			"setenv active_partition 1; " \
		"elif test \"${active_system}\" -eq \"1\"; then " \
			"setenv determined_active_system 1; " \
			"setenv active_partition 2; " \
		"else " \
			"echo \"Could not determine which system is the active one.\"; " \
			"echo \"Assume that system 0 is the active one.\"; " \
			"setenv determined_active_system 0; " \
			"setenv active_partition 1; " \
		"fi; " \
		"echo Active system is ${determined_active_system} (MMC partition is ${active_partition}) && " \
		"echo Copy Linux from SD to RAM... && " \
		"load mmc 0:${active_partition} ${kernel_addr_r} boot/${bootfile} && " \
		"load mmc 0:${active_partition} ${ramdisk_addr_r} boot/${ramdiskfile} && " \
		"bootm ${kernel_addr_r} ${ramdisk_addr_r} ${fdtcontroladdr}\0" \
	"splash_screen=echo Show splash screen... && " \
		"mango video bg.hex ffffff;" \
		"mango video fg.hex 000000;" \
		"mango video fill;" \
		"mango config load ${bmp_addr_r} /splash.bmp ${bmp_maxsize} && " \
		"bmp display ${bmp_addr_r} m m || mango video sync; " \
		"fdt addr ${fdtcontroladdr} && " \
		"fdt get value board / model && " \
		"if test \"${board}\" = \"SBT Instruments Zeus\"; then " \
			"if button swab; then " \
				"mango video cursor.px 53 440; " \
				"lcdputs \"Do not remove vial\"; " \
			"else " \
				"mango video cursor.px 95 440; " \
				"lcdputs \"Initializing...\"; " \
			"fi; " \
		"fi; \0" \
	"pmic_early_shutdown=echo Check if we need to shut down early... &&" \
		"mango pmic wakereason wakereason;" \
		"echo PMIC woke due to \"${wakereason}\" event;" \
		"if test \"${wakereason}\" = \"charging\"; then " \
			"mango video bg.hex 000000;" \
			"mango video fg.hex ffffff;" \
			"mango video fill;" \
			"mango resource getaddr battery-charging.bmp bmp_addr_r && " \
			"bmp display ${bmp_addr_r} m m || mango video sync;" \
			"sleep 5;" \
			"mango pmic shutdown;" \
		"fi\0" \
	"mango_boot=" \
		"run pmic_early_shutdown;" \
		"run splash_screen; " \
		"run dualcopy_mmcboot\0" \
	DFU_ALT_INFO \
	BOOTENV

#endif /* __CONFIG_ZYNQ_GREEN_MANGO_H */
