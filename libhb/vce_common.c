/* vce_common.c
 *
 * Copyright (c) 2003-2026 HandBrake Team
 * This file is part of the HandBrake source code.
 * Homepage: <http://handbrake.fr/>.
 * It may be used under the terms of the GNU General Public License v2.
 * For full terms see the file COPYING file or visit http://www.gnu.org/licenses/gpl-2.0.html
 */

#include "handbrake/project.h"
#include "handbrake/handbrake.h"
#include "handbrake/hbffmpeg.h"
#include "handbrake/vce_common.h"

static int is_vcn_available = -1;
static int is_vcn_hevc_available = -1;
static int is_vcn_av1_available = -1;

#if HB_PROJECT_FEATURE_VCE

static int is_vcn_decoder_available = -1;

#include "AMF/core/Factory.h"
#include "AMF/components/VideoEncoderVCE.h"
#include "AMF/components/VideoEncoderHEVC.h"
#include "AMF/components/VideoEncoderAV1.h"
#include "AMF/components/VideoDecoderUVD.h"

static AMF_RESULT check_component_available(const wchar_t *componentID)
{
    amf_handle          libHandle = NULL;
    AMFInit_Fn          initFun;
    AMFFactory         *factory = NULL;
    AMFContext         *context = NULL;
    AMFContext1        *context1 = NULL;
    AMFComponent       *component = NULL;
    AMFCaps            *componentCaps = NULL;
    AMF_RESULT          result = AMF_FAIL;

    libHandle = hb_dlopen(AMF_DLL_NAMEA);

    if(!libHandle)
    {
        result =  AMF_FAIL;
        goto clean;
    }

    initFun = (AMFInit_Fn)(hb_dlsym(libHandle, AMF_INIT_FUNCTION_NAME));
    if(!initFun)
    {
        result = AMF_FAIL;
        hb_error("VCE: Load Library Failed");
        goto clean;
    }

    result = initFun(AMF_FULL_VERSION, &factory);
    if(result != AMF_OK)
    {
        hb_error("VCE: Init Failed");
        goto clean;
    }

    result = factory->pVtbl->CreateContext(factory, &context);
    if(result != AMF_OK)
    {
        hb_error("VCE: Context Failed");
        goto clean;
    }

    result = context->pVtbl->InitDX11(context, NULL, AMF_DX11_1);
    if (result != AMF_OK) {
        result = context->pVtbl->InitDX9(context, NULL);
        if (result != AMF_OK) {
            AMFGuid guid = IID_AMFContext1();
            result = context->pVtbl->QueryInterface(context, &guid, (void**)&context1);
            if (result != AMF_OK) {
                hb_error("VCE: CreateContext1() failed");
                goto clean;
            }

            result = context1->pVtbl->InitVulkan(context1, NULL);
            if (result != AMF_OK) {
                if (result == AMF_NOT_SUPPORTED)
                    hb_error("VCE: AMF via Vulkan is not supported on the given device.\n");
                else
                    hb_error("VCE: AMF failed to initialise on the given Vulkan device.\n");
                goto clean;
            }
        }
    }

    result = factory->pVtbl->CreateComponent(factory, context, componentID, &component);

    if(result != AMF_OK)
    {
        goto clean;
    }

    result = component->pVtbl->GetCaps(component, &componentCaps);

clean:
    if (componentCaps)
    {
        componentCaps->pVtbl->Clear(componentCaps);
        componentCaps->pVtbl->Release(componentCaps);
        componentCaps = NULL;
    }
    if (component)
    {
        component->pVtbl->Terminate(component);
        component->pVtbl->Release(component);
        component = NULL;
    }
    if (context)
    {
        context->pVtbl->Terminate(context);
        context->pVtbl->Release(context);
        context = NULL;
    }
    if (context1)
    {
        context1->pVtbl->Terminate(context1);
        context1->pVtbl->Release(context1);
        context1 = NULL;
    }
    if(libHandle)
    {
        hb_dlclose(libHandle);
    }

    return result;
}

int hb_vce_h264_available()
{
    if (hb_is_hardware_disabled())
    {
        return 0;
    }
    
    if (is_vcn_available != -1)
    {
        return is_vcn_available;
    }

    is_vcn_available = (check_component_available(AMFVideoEncoderVCE_AVC) == AMF_OK) ? 1 : 0;
    if (is_vcn_available == 1)
    {
        hb_log("vcn: is available");
    } 
    else 
    {
        hb_log("vcn: not available on this system");
    }
    
    return is_vcn_available;
}

int hb_vce_h265_available()
{
    if (hb_is_hardware_disabled())
    {
        return 0;
    }
    
    if (is_vcn_hevc_available != -1)
    {
        return is_vcn_hevc_available;
    }

    is_vcn_hevc_available = (check_component_available(AMFVideoEncoder_HEVC) == AMF_OK) ? 1 : 0;
    return is_vcn_hevc_available;
}

int hb_vce_av1_available()
{
    if (hb_is_hardware_disabled())
    {
        return 0;
    }

    if (is_vcn_av1_available != -1)
    {
        return is_vcn_av1_available;
    }

    is_vcn_av1_available = (check_component_available(AMFVideoEncoder_AV1) == AMF_OK) ? 1 : 0;
    return is_vcn_av1_available;
}

int hb_map_vce_preset_name(int vcodec, const char *preset)
{
    if (preset)
    {
        if (vcodec == HB_VCODEC_FFMPEG_VCE_AV1 ||
            vcodec == HB_VCODEC_FFMPEG_VCE_AV1_10BIT)
        {
            if (strcmp(preset, "high quality") == 0) {
                return AMF_VIDEO_ENCODER_AV1_QUALITY_PRESET_HIGH_QUALITY;
            }  else if (strcmp(preset, "quality") == 0) {
                return AMF_VIDEO_ENCODER_AV1_QUALITY_PRESET_QUALITY;
            } else if (strcmp(preset, "balanced") == 0) {
                return AMF_VIDEO_ENCODER_AV1_QUALITY_PRESET_BALANCED;
            } else if (strcmp(preset, "speed") == 0) {
                return AMF_VIDEO_ENCODER_AV1_QUALITY_PRESET_SPEED;
            }
        }
        else if (vcodec == HB_VCODEC_FFMPEG_VCE_H265 ||
                vcodec == HB_VCODEC_FFMPEG_VCE_H265_10BIT)
        {
            if (strcmp(preset, "quality") == 0) {
                return AMF_VIDEO_ENCODER_HEVC_QUALITY_PRESET_QUALITY;
            } else if (strcmp(preset, "balanced") == 0) {
                return AMF_VIDEO_ENCODER_HEVC_QUALITY_PRESET_BALANCED;
            } else if (strcmp(preset, "speed") == 0) {
                return AMF_VIDEO_ENCODER_HEVC_QUALITY_PRESET_SPEED;
            }
        }
        else if (vcodec == HB_VCODEC_FFMPEG_VCE_H264)
        {
            if (strcmp(preset, "quality") == 0) {
                return AMF_VIDEO_ENCODER_QUALITY_PRESET_QUALITY;
            } else if (strcmp(preset, "balanced") == 0) {
                return AMF_VIDEO_ENCODER_QUALITY_PRESET_BALANCED;
            } else if (strcmp(preset, "speed") == 0) {
                return  AMF_VIDEO_ENCODER_QUALITY_PRESET_SPEED;
            }
        }
    }
    return 0;
}

int hb_check_amfdec_available()
{
    if (hb_is_hardware_disabled())
    {
        return 0;
    }

    if (is_vcn_decoder_available != -1)
    {
        return is_vcn_decoder_available;
    }

    is_vcn_decoder_available = (check_component_available(AMFVideoDecoderUVD_H264_AVC) == AMF_OK) ? 1 : 0;
    if (is_vcn_decoder_available == 1)
    {
        hb_log("vcn decoder: is available");
    }
    else
    {
        hb_log("vcn decoder: not available on this system");
    }

    return is_vcn_decoder_available;
}

int hb_vce_are_filters_supported(hb_list_t *filters)
{
    int num_sw_filters = 0;

    if (filters == NULL)
    {
        return 0;
    }

    for (int i = 0; i < hb_list_count(filters); i++)
    {
        hb_filter_object_t *filter = hb_list_item(filters, i);
        switch (filter->id)
        {
            // AMF VPP-capable filters.
            case HB_FILTER_ADAPTER:
            case HB_FILTER_FORMAT:
            case HB_FILTER_CROP_SCALE:
                break;
            case HB_FILTER_VFR:
            {
                // frame-drop-mode=0 does not access frame data.
                int frame_drop_mode = hb_dict_get_int(filter->settings, "frame-drop-mode");
                if (frame_drop_mode != 0)
                {
                    num_sw_filters++;
                }
                break;
            }
            default:
                // Includes ROTATE and all other SW frame-processing filters.
                num_sw_filters++;
                break;
        }
    }

    return num_sw_filters == 0;
}

#else // !HB_PROJECT_FEATURE_VCE

int hb_vce_h264_available()
{
    if (is_vcn_available != -1)
    {
        return is_vcn_available;
    }
    
    is_vcn_available = -2;
    hb_log("vcn: not compiled into this build.");
    
    return -1;
}

int hb_vce_h265_available()
{
    if (is_vcn_hevc_available != -1)
    {
        return is_vcn_hevc_available;
    }
    
    is_vcn_hevc_available = -2;
    
    return -1; 
}

int hb_vce_av1_available()
{
    if (is_vcn_av1_available != -1)
    {
        return is_vcn_av1_available;
    }

    is_vcn_av1_available = -2;

    return -1;
}

int hb_map_vce_preset_name(int vcodec, const char *preset)
{
    return 0;
}

int hb_check_amfdec_available()
{
    #if HB_PROJECT_FEATURE_AMFDEC
        return 1;
    #else
        return 0;
    #endif
}

int hb_vce_are_filters_supported(hb_list_t *filters)
{
    return 0;
}

#endif // HB_PROJECT_FEATURE_VCE

#if HB_PROJECT_FEATURE_AMFDEC
static const char * vce_decode_get_codec_name(enum AVCodecID codec_id)
{
    switch (codec_id)
    {
        case AV_CODEC_ID_H264:
            return "h264_amf";

        case AV_CODEC_ID_HEVC:
            return "hevc_amf";

        case AV_CODEC_ID_AV1:
            return "av1_amf";

#if defined(_WIN32)
        case AV_CODEC_ID_VP9:
            return "vp9_amf";
#endif
        default:
            return NULL;
    }
    return NULL;
}
#endif

static void * find_decoder(int codec_param)
{
#if HB_PROJECT_FEATURE_AMFDEC
    if (!hb_check_amfdec_available())
        return NULL;

    const char *codec_name = vce_decode_get_codec_name(codec_param);
    return codec_name != NULL ? (void *)avcodec_find_decoder_by_name(codec_name) : NULL;
#endif
    return NULL;
}

static const int vce_encoders[] =
{
    HB_VCODEC_FFMPEG_VCE_H264,
    HB_VCODEC_FFMPEG_VCE_H265,
    HB_VCODEC_FFMPEG_VCE_H265_10BIT,
    HB_VCODEC_FFMPEG_VCE_AV1,
    HB_VCODEC_FFMPEG_VCE_AV1_10BIT,
    HB_VCODEC_INVALID
};

hb_hwaccel_t hb_hwaccel_amfdec =
{
    .id           = HB_DECODE_AMFDEC,
    .name         = "amfdec",
    .encoders     = vce_encoders,
    .type         = AV_HWDEVICE_TYPE_AMF,
    .hw_pix_fmt   = AV_PIX_FMT_AMF_SURFACE,
    .can_filter   = hb_vce_are_filters_supported,
    .find_decoder = find_decoder,
    .caps         = HB_HWACCEL_CAP_SCAN
};
