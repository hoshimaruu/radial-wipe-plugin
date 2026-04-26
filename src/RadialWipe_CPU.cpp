/************************************************************************************/
/* The MIT License (MIT)                                                            */
/* Copyright (c) 2016 Bartlomiej Walczak                                             */
/*                                                                                  */
/* Permission is hereby granted, free of charge, to any person obtaining a copy     */
/* of this software and associated documentation files (the "Software"), to deal    */
/* in the Software without restriction...                                           */
/************************************************************************************/

#include "RadialWipe.h"
#include <windows.h>

typedef struct RadialInfo {
    PF_FpLong startAngle;
    PF_FpLong completionAngle;
    A_long x_t;
    A_long y_t;
    A_Boolean clockwise;
} RadialInfo;

static PF_Err
About(
    PF_InData* in_data,
    PF_OutData* out_data,
    PF_ParamDef* params[],
    PF_LayerDef* output)
{
    AEGP_SuiteHandler suites(in_data->pica_basicP);

    suites.ANSICallbacksSuite1()->sprintf(
        out_data->return_msg,
        "%s v%d.%d\r%s\r\rmade by hoshimaru (˵ •̀ ᴗ - ˵ ) ✧",
        strName.c_str(),
        PLUGIN_MAJOR_VERSION,
        PLUGIN_MINOR_VERSION,
        strDescription.c_str()
    );
    return PF_Err_NONE;
}

static PF_Err
GlobalSetup(
    PF_InData* in_data,
    PF_OutData* out_data,
    PF_ParamDef* params[],
    PF_LayerDef* output)
{
    out_data->my_version = PF_VERSION(
        PLUGIN_MAJOR_VERSION,
        PLUGIN_MINOR_VERSION,
        PLUGIN_BUG_VERSION,
        PLUGIN_STAGE_VERSION,
        PLUGIN_BUILD_VERSION);

    out_data->out_flags |= PF_OutFlag_PIX_INDEPENDENT;

    out_data->out_flags2 = PF_OutFlag2_FLOAT_COLOR_AWARE;

    //out_data->out_flags2 = PF_OutFlag2_SUPPORTS_SMART_RENDER |
    //    PF_OutFlag2_FLOAT_COLOR_AWARE |
    //    PF_OutFlag2_DOESNT_NEED_EMPTY_PIXELS;

    if (in_data->appl_id == 'PrMr') {
        //auto pixelFormatSuite =
        //    AEFX_SuiteScoper<PF_PixelFormatSuite1>(
        //        in_data,
        //        kPFPixelFormatSuite,
        //        kPFPixelFormatSuiteVersion1,
        //        out_data);

        //(*pixelFormatSuite->ClearSupportedPixelFormats)(in_data->effect_ref);
        ////(*pixelFormatSuite->AddSupportedPixelFormat)(
        ////    in_data->effect_ref,
        ////    PrPixelFormat_VUYA_4444_32f);
        //(*pixelFormatSuite->AddSupportedPixelFormat)(
        //    in_data->effect_ref,
        //    PrPixelFormat_BGRA_4444_32f);
        ////(*pixelFormatSuite->AddSupportedPixelFormat)(
        ////    in_data->effect_ref,
        ////    PrPixelFormat_VUYA_4444_8u);
        //(*pixelFormatSuite->AddSupportedPixelFormat)(
        //    in_data->effect_ref,
        //    PrPixelFormat_BGRA_4444_8u);
    }

    return PF_Err_NONE;
}

static PF_Err
ParamsSetup(
    PF_InData* in_data,
    PF_OutData* out_data,
    PF_ParamDef* params[],
    PF_LayerDef* output)
{
    PF_Err      err = PF_Err_NONE;
    PF_ParamDef def;

    AEFX_CLR_STRUCT(def);

    PF_ADD_POINT("Anchor Point", 50, 50, FALSE, CENTER_DISK_ID);

    AEFX_CLR_STRUCT(def);
    PF_ADD_FLOAT_SLIDERX("Completion", 0, 100, 0, 100, 0, PF_Precision_TENTHS, 0, 0, AMOUNT_DISK_ID);

    AEFX_CLR_STRUCT(def);
    PF_ADD_FLOAT_SLIDERX("Start Angle", 0, 360, 0, 360, 0, PF_Precision_TENTHS, 0, 0, SIZE_DISK_ID);

    AEFX_CLR_STRUCT(def);
    PF_ADD_POPUP("Direction", 2, 1, "Clockwise|Counter-clockwise", ROUNDNESS_DISK_ID);

    AEFX_CLR_STRUCT(def)
        PF_ADD_BUTTON("made by hoshimaru", ":p", NULL, NULL, NULL);
    out_data->num_params = VIG_NUM_PARAMS;
    return err;


}

static PF_FpLong
CalculateBlendingAmount(
    void* refcon,
    A_long  xL,
    A_long  yL)
{
    RadialInfo* riP = reinterpret_cast<RadialInfo*>(refcon);

    if (!riP) {
        return 0.0;
    }

    PF_FpLong dx = static_cast<PF_FpLong>(xL - riP->x_t);
    PF_FpLong dy = static_cast<PF_FpLong>(yL - riP->y_t);

    PF_FpLong angle = atan2(dy, dx) * 180.0 / PF_PI;

    if (angle < 0.0) {
        angle += 360.0;
    }

    angle -= riP->startAngle;
    if (angle < 0.0) {
        angle += 360.0;
    }

    if (!riP->clockwise) {
        angle = 360.0 - angle;
        if (angle >= 360.0) {
            angle = 0.0;
        }
    }

    if (riP->completionAngle <= 0.0) {
        return 0.0;
    }

    return (angle < riP->completionAngle) ? 1.0 : 0.0;
}

static PF_Err
DrawRadial32(
    void* refcon,
    A_long          xL,
    A_long          yL,
    PF_PixelFloat* inP,
    PF_PixelFloat* outP)
{
    PF_Err err = PF_Err_NONE;
    PF_FpLong visible = CalculateBlendingAmount(refcon, xL, yL);

    if (visible >= 1.0) {
        *outP = *inP;
    }
    else {
        outP->alpha = 0;
        outP->red = 0;
        outP->green = 0;
        outP->blue = 0;
    }

    return err;
}

static PF_Err
DrawRadial16(
    void* refcon,
    A_long      xL,
    A_long      yL,
    PF_Pixel16* inP,
    PF_Pixel16* outP)
{
    PF_Err err = PF_Err_NONE;
    PF_FpLong visible = CalculateBlendingAmount(refcon, xL, yL);

    if (visible >= 1.0) {
        *outP = *inP;
    }
    else {
        outP->alpha = 0;
        outP->red = 0;
        outP->green = 0;
        outP->blue = 0;
    }

    return err;
}

static PF_Err
DrawRadial8(
    void* refcon,
    A_long      xL,
    A_long      yL,
    PF_Pixel8* inP,
    PF_Pixel8* outP)
{
    PF_Err err = PF_Err_NONE;
    PF_FpLong visible = CalculateBlendingAmount(refcon, xL, yL);

    if (visible >= 1.0) {
        *outP = *inP;
    }
    else {
        outP->alpha = 0;
        outP->red = 0;
        outP->green = 0;
        outP->blue = 0;
    }

    return err;

    //*outP = *inP;
    //return PF_Err_NONE;
}

static PF_Err
Render(
    PF_InData* in_data,
    PF_OutData* out_data,
    PF_ParamDef* params[],
    PF_LayerDef* output)
{
    PF_Err              err = PF_Err_NONE;
    AEGP_SuiteHandler   suites(in_data->pica_basicP);

    RadialInfo          riP;
    AEFX_CLR_STRUCT(riP);
    A_long              linesL = 0;

    linesL = output->height;

    if (params[VIG_AMOUNT]->u.fs_d.value >= 100.0)
    {
        ERR(PF_COPY(&params[VIG_INPUT]->u.ld, output, NULL, NULL));
    }
    else {
        riP.completionAngle = params[VIG_AMOUNT]->u.fs_d.value * 3.6;
        riP.startAngle = params[VIG_SIZE]->u.fs_d.value;
        riP.x_t = static_cast<A_long>(round(FIX_2_FLOAT(params[VIG_CENTER]->u.td.x_value)));
        riP.y_t = static_cast<A_long>(round(FIX_2_FLOAT(params[VIG_CENTER]->u.td.y_value)));
        riP.clockwise = (params[VIG_ROUNDNESS]->u.pd.value == 1);

        switch (PF_WORLD_IS_DEEP(output)) {
        case TRUE:
            ERR(suites.Iterate16Suite1()->iterate(
                in_data,
                0,
                linesL,
                &params[VIG_INPUT]->u.ld,
                NULL,
                (void*)&riP,
                DrawRadial16,
                output));
            break;

        case FALSE:
        default:
            ERR(suites.Iterate8Suite1()->iterate(
                in_data,
                0,
                linesL,
                &params[VIG_INPUT]->u.ld,
                NULL,
                (void*)&riP,
                DrawRadial8,
                output));
            break;
        }
        //if (in_data->appl_id == 'PrMr') {
        //    AEFX_SuiteScoper<PF_PixelFormatSuite1> pixelFormatSuite(
        //        in_data,
        //        kPFPixelFormatSuite,
        //        kPFPixelFormatSuiteVersion1,
        //        out_data);

        //    PrPixelFormat destinationPixelFormat = PrPixelFormat_BGRA_4444_8u;
        //    pixelFormatSuite->GetPixelFormat(output, &destinationPixelFormat);

        //    AEFX_SuiteScoper<PF_Iterate8Suite1> iterate8Suite(
        //        in_data,
        //        kPFIterate8Suite,
        //        kPFIterate8SuiteVersion1,
        //        out_data);

        //    switch (destinationPixelFormat)
        //    {
        //    case PrPixelFormat_BGRA_4444_8u:
        //    //case PrPixelFormat_VUYA_4444_8u:
        //        OutputDebugStringA("Before iterate8\n");
        //        ERR(iterate8Suite->iterate(
        //            in_data,
        //            0,
        //            linesL,
        //            &params[VIG_INPUT]->u.ld,
        //            NULL,
        //            (void*)&riP,
        //            DrawRadial8,
        //            output));
        //        OutputDebugStringA("After iterate8\n");
        //        break;

        //    case PrPixelFormat_BGRA_4444_32f:
        //    //case PrPixelFormat_VUYA_4444_32f:
        //        ERR(suites.IterateFloatSuite1()->iterate(
        //            in_data,
        //            0,
        //            linesL,
        //            &params[VIG_INPUT]->u.ld,
        //            NULL,
        //            (void*)&riP,
        //            DrawRadial32,
        //            output));
        //        break;

        //    default:
        //        ERR(PF_COPY(&params[VIG_INPUT]->u.ld, output, NULL, NULL));
        //        break;
        //    }
        // }
    }
    return err;
}

static PF_Err
PreRender(
    PF_InData* in_data,
    PF_OutData* out_data,
    PF_PreRenderExtra* extra)
{
    PF_Err err = PF_Err_NONE;
    PF_RenderRequest req = extra->input->output_request;
    PF_CheckoutResult in_result;

    req.channel_mask = PF_ChannelMask_ALPHA | PF_ChannelMask_RED | PF_ChannelMask_GREEN | PF_ChannelMask_BLUE;
    req.preserve_rgb_of_zero_alpha = TRUE;

    ERR(extra->cb->checkout_layer(
        in_data->effect_ref,
        VIG_INPUT,
        VIG_INPUT,
        &req,
        in_data->current_time,
        in_data->time_step,
        in_data->time_scale,
        &in_result));

    UnionLRect(&in_result.result_rect, &extra->output->result_rect);
    UnionLRect(&in_result.max_result_rect, &extra->output->max_result_rect);

    return err;
}

static PF_Err
SmartRenderProper(
    PF_InData* in_data,
    PF_EffectWorld* input,
    PF_ParamDef* params[],
    PF_OutData* out_data,
    PF_EffectWorld* output)
{
    PF_Err         err = PF_Err_NONE, err2 = PF_Err_NONE;
    RadialInfo     riP;
    PF_Point       origin;
    PF_Rect        areaR;
    PF_PixelFormat format = PF_PixelFormat_INVALID;
    PF_WorldSuite2* wsP = NULL;

    AEGP_SuiteHandler suites(in_data->pica_basicP);

    ERR(AEFX_AcquireSuite(
        in_data,
        out_data,
        kPFWorldSuite,
        kPFWorldSuiteVersion2,
        "Couldn't load suite.",
        (void**)&wsP));

    if (!err) {
        if (params[VIG_AMOUNT]->u.fs_d.value >= 100.0)
        {
            areaR.left = -in_data->output_origin_x;
            areaR.top = -in_data->output_origin_y;
            areaR.bottom = areaR.top + output->height;
            areaR.right = areaR.left + output->width;

            err = PF_COPY(input, output, &areaR, NULL);
        }
        else {
            riP.completionAngle = params[VIG_AMOUNT]->u.fs_d.value * 3.6;
            riP.startAngle = params[VIG_SIZE]->u.fs_d.value;
            riP.x_t = static_cast<A_long>(
                round(FIX_2_FLOAT(params[VIG_CENTER]->u.td.x_value) - input->origin_x));
            riP.y_t = static_cast<A_long>(
                round(FIX_2_FLOAT(params[VIG_CENTER]->u.td.y_value) - input->origin_y));
            riP.clockwise = (params[VIG_ROUNDNESS]->u.pd.value == 1);

            origin.h = in_data->output_origin_x;
            origin.v = in_data->output_origin_y;

            areaR.top = areaR.left = 0;
            areaR.right = output->width;
            areaR.bottom = output->height;

            ERR(wsP->PF_GetPixelFormat(input, &format));

            switch (format) {

            case PF_PixelFormat_ARGB128:
                ERR(suites.IterateFloatSuite1()->iterate_origin(
                    in_data,
                    0,
                    output->height,
                    input,
                    &areaR,
                    &origin,
                    (void*)(&riP),
                    DrawRadial32,
                    output));
                break;

            case PF_PixelFormat_ARGB64:
                ERR(suites.Iterate16Suite1()->iterate_origin(
                    in_data,
                    0,
                    output->height,
                    input,
                    &areaR,
                    &origin,
                    (void*)(&riP),
                    DrawRadial16,
                    output));
                break;

            case PF_PixelFormat_ARGB32:
                ERR(suites.Iterate8Suite1()->iterate_origin(
                    in_data,
                    0,
                    output->height,
                    input,
                    &areaR,
                    &origin,
                    (void*)(&riP),
                    DrawRadial8,
                    output));
                break;

            default:
                areaR.left = 0;
                areaR.top = 0;
                areaR.right = output->width;
                areaR.bottom = output->height;

                ERR(PF_COPY(input, output, &areaR, NULL));
                break;
            }
        }
    }
    ERR2(AEFX_ReleaseSuite(
        in_data,
        out_data,
        kPFWorldSuite,
        kPFWorldSuiteVersion2,
        "Couldn't release suite."));
    return err;
}

static PF_Err
SmartRender(
    PF_InData* in_data,
    PF_OutData* out_data,
    PF_SmartRenderExtra* extra)
{
    PF_Err         err = PF_Err_NONE, err2 = PF_Err_NONE;

    PF_EffectWorld* input_worldP = NULL, * output_worldP = NULL;

    PF_ParamDef params[VIG_NUM_PARAMS];
    PF_ParamDef* paramsP[VIG_NUM_PARAMS];

    AEFX_CLR_STRUCT(params);

    for (int i = 0; i < VIG_NUM_PARAMS; i++)
    {
        paramsP[i] = &params[i];
    }

    ERR(extra->cb->checkout_layer_pixels(in_data->effect_ref, VIG_INPUT, &input_worldP));
    ERR(extra->cb->checkout_output(in_data->effect_ref, &output_worldP));

    ERR(PF_CHECKOUT_PARAM(in_data, VIG_CENTER, in_data->current_time, in_data->time_step, in_data->time_scale, &params[VIG_CENTER]));
    ERR(PF_CHECKOUT_PARAM(in_data, VIG_AMOUNT, in_data->current_time, in_data->time_step, in_data->time_scale, &params[VIG_AMOUNT]));
    ERR(PF_CHECKOUT_PARAM(in_data, VIG_ROUNDNESS, in_data->current_time, in_data->time_step, in_data->time_scale, &params[VIG_ROUNDNESS]));
    ERR(PF_CHECKOUT_PARAM(in_data, VIG_SIZE, in_data->current_time, in_data->time_step, in_data->time_scale, &params[VIG_SIZE]));

    ERR(SmartRenderProper(
        in_data,
        input_worldP,
        paramsP,
        out_data,
        output_worldP));

    ERR2(PF_CHECKIN_PARAM(in_data, &params[VIG_CENTER]));
    ERR2(PF_CHECKIN_PARAM(in_data, &params[VIG_SIZE]));
    ERR2(PF_CHECKIN_PARAM(in_data, &params[VIG_ROUNDNESS]));
    ERR2(PF_CHECKIN_PARAM(in_data, &params[VIG_AMOUNT]));

    return err;
}

DllExport
PF_Err
EntryPointFunc(
    PF_Cmd cmd,
    PF_InData* in_data,
    PF_OutData* out_data,
    PF_ParamDef* params[],
    PF_LayerDef* output,
    void* extra)
{
    PF_Err err = PF_Err_NONE;

    try {
        switch (cmd) {

        case PF_Cmd_ABOUT:
            err = About(in_data, out_data, params, output);
            break;

        case PF_Cmd_GLOBAL_SETUP:
            err = GlobalSetup(in_data, out_data, params, output);
            break;

        case PF_Cmd_PARAMS_SETUP:
            err = ParamsSetup(in_data, out_data, params, output);
            break;

        case PF_Cmd_RENDER:
            err = Render(in_data, out_data, params, output);
            break;

        //case PF_Cmd_SMART_PRE_RENDER:
        //    err = PreRender(in_data, out_data, (PF_PreRenderExtra*)extra);
        //    break;

        //case PF_Cmd_SMART_RENDER:
        //    err = SmartRender(in_data, out_data, (PF_SmartRenderExtra*)extra);
        //    break;
        }
    }
    catch (PF_Err& thrown_err) {
        err = thrown_err;
    }

    return err;
}