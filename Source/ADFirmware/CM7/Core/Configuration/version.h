/**
 ********************************************************************************
 * @file	version.h
 *
 * @brief	Firmware version definition.
 * 			Single source of truth for the Energy Profiler Probe firmware
 * 			version. The firmware version follows the MAJOR.MINOR.PATCH scheme
 * 			and is independent of the host communication protocol version.
 *
 * @author	Haris Turkmanovic
 * @email	haris.turkmanovic@gmail.com
 * @date	December 2026
 ********************************************************************************
 */
#ifndef CORE_CONFIGURATION_VERSION_H_
#define CORE_CONFIGURATION_VERSION_H_
/**
 * @defgroup FW_VERSION_GROUP Firmware version
 * @{
 */
/**
 * @brief Helper macros used for converting numeric version components to string
 */
#define FW_VERSION_STR_HELPER(x)	#x
#define FW_VERSION_STR(x)			FW_VERSION_STR_HELPER(x)

/**
 * @brief Firmware version components (MAJOR.MINOR.PATCH)
 */
#define FW_VERSION_MAJOR			2
#define FW_VERSION_MINOR			5
#define FW_VERSION_PATCH			0

/**
 * @brief Host communication protocol version
 *
 * 			Increment only when the control/stream message contract between the
 * 			firmware and the host changes. Independent of the firmware version.
 */
#define FW_PROTOCOL_VERSION			1

/**
 * @brief Firmware version as a string literal (e.g. "2.5.0")
 */
#define FW_VERSION_STRING			FW_VERSION_STR(FW_VERSION_MAJOR) "." \
									FW_VERSION_STR(FW_VERSION_MINOR) "." \
									FW_VERSION_STR(FW_VERSION_PATCH)
/**
 * @}
 */
#endif /* CORE_CONFIGURATION_VERSION_H_ */
