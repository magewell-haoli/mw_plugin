////////////////////////////////////////////////////////////////////////////////
// CONFIDENTIAL and PROPRIETARY software of Magewell Electronics Co., Ltd.
// Copyright (c) 2011-2026 Magewell Electronics Co., Ltd. (Nanjing)
// All rights reserved.
// This copyright notice MUST be reproduced on all authorized copies.
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "fourcc.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MW_PLUGIN_VERSION_NUMBER 1000004

typedef enum _mw_plugin_video_stream_index {
    e_video_stream_index_main = 0,  // Main Stream
    e_video_stream_index_sub,       // Sub stream
    e_video_stream_index_shq,       // SpeedHQ stream, NDI|HB program stream
    e_video_stream_index_prvw,      // Preview stream, default for NDI|HB、 NDI|HX2 and NDI|HX3

    e_video_stream_index_max
} mw_plugin_video_stream_index_t;

typedef struct _mw_plugin_time_code {
    bool    valid;
    uint8_t hours;      // Hours (0-23)
    uint8_t minutes;    // Minutes (0-59)
    uint8_t seconds;    // Seconds (0-59)
    uint8_t frames;     // Frame count within the second
    uint8_t drop_flag;  // 1 if drop-frame timecode, 0 otherwise
} mw_plugin_time_code_t;

typedef struct _mw_plugin_video_frame {
    mw_fourcc_t fourcc;        // Pixel format, e.g. MW_FOURCC_YUYV, MW_FOURCC_NV12
    uint16_t cx;            // Frame width in pixels
    uint16_t cy;            // Frame height in pixels; for interlaced video, field height is cy / 2
    uint32_t frame_duration;// Frame duration in 100ns units
    bool interlaced;        // true if the frame is interlaced

    int num_planes;         // Number of data planes (1-4)
    struct {
        void *p_plane;      // Pointer to plane data buffer
        uint32_t nbytes;    // Number of valid bytes in the plane
        uint32_t stride;    // Stride in bytes per row
    } planes[4];            // Plane descriptors

    mw_plugin_time_code_t time_code;    // TimeCode info

    uint32_t cap_delay_ms;  // Time since frame captured
} mw_plugin_video_frame_t;

typedef struct _mw_plugin_audio_frame {
    mw_fourcc_t fourcc;        // Audio sample format, e.g. MW_FOURCC_IF32
    uint32_t sample_rate;   // Sample rate in Hz
    uint16_t num_channels;  // Number of audio channels
    uint32_t num_samples;   // Samples per channel

    void *p_data;           // Pointer to audio data buffer
    uint32_t nbytes;        // Number of valid bytes in the buffer

    uint32_t cap_delay_ms;  // Time since frame captured
} mw_plugin_audio_frame_t;

/** @brief Get the version number of the MW plugin.
    @return Plugin version number. */
int mw_plugin_version();

/** @brief Initialize the MW plugin.
    @param conf_path Pointer to the configuration file path.
    @return true on success, false on failure. */
bool mw_plugin_init(const char *conf_path);

/** @brief Shutdown the MW plugin and release resources. */
void mw_plugin_shutdown();

/** @brief Create metadata string for a video frame.
 * You should call this function immediately after capture the video frame. The metadata for NDIlib_video_frame_v2_t should contain this.
    @param p_video_frame Pointer to the video frame descriptor.
    @return Allocated metadata string, or NULL on failure. The string length must not exceed 255. */
char* mw_plugin_video_frame_metadata_create(uint32_t stream_index, const mw_plugin_video_frame_t *p_video_frame);

/** @brief Free the metadata string returned by mw_plugin_video_frame_metadata_create. */
void mw_plugin_video_frame_metadata_free(uint32_t stream_index, char *metadata);

/** @brief Create metadata string for an audio frame.
 * You should call this function immediately after capture the audio frame. The metadata for NDIlib_audio_frame_v3_t should contain this.
    @param p_audio_frame Pointer to the audio frame descriptor.
    @return Allocated metadata string, or NULL on failure. The string length must not exceed 255. */
char* mw_plugin_audio_frame_metadata_create(const mw_plugin_audio_frame_t *p_audio_frame);

/** @brief Free the metadata string returned by mw_plugin_audio_frame_metadata_create. */
void mw_plugin_audio_frame_metadata_free(char *metadata);

/** @brief Create metadata string for the NDI source. The config data for NDIlib_send_create_v2 should contain this.
 * The NDI sender should config discovery server, then get the metadata by NDIlib_find_get_current_sources_v2.
    @return Allocated metadata string, or NULL on failure. The string length must not exceed 255. */
char* mw_plugin_ndi_source_metadata_create();

/** @brief Free the metadata string returned by mw_plugin_ndi_source_metadata_create. */
void mw_plugin_ndi_source_metadata_free(char *metadata);

#ifdef __cplusplus
}  /* end of the 'extern "C"' block */
#endif