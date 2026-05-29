/**
 * A_3_5: 功能到表达指令映射表
 * 【不需改动 - 已完成】
 */
#include "xiaoa_core_internal.h"
#include "xiaoa_function_map.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "A_3_5";

expression_cmd_t A_3_5_make_cmd(xiaoa_func_t func, const char *text)
{
    expression_cmd_t cmd = {0};
    cmd.interrupt_policy = "normal";
    cmd.text = "";

    switch (func) {
    case FUNC_A1:
        cmd.function_id="A1"; cmd.func="A1"; cmd.image="P4"; cmd.image_file="img_hug.png";
        cmd.light="灯光B"; cmd.audio="V1"; cmd.audio_file="aud_hug.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=2500; cmd.duration_ms=2500;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_A2:
        cmd.function_id="A2"; cmd.func="A2"; cmd.image="P5"; cmd.image_file="img_dizzy.png";
        cmd.light="灯光D"; cmd.audio="V2"; cmd.audio_file="aud_dizzy.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_B1:
        cmd.function_id="B1"; cmd.func="B1"; cmd.image="P1"; cmd.image_file="img_idle.png";
        cmd.light="灯光A"; cmd.audio="NONE"; cmd.audio_file="";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=0; cmd.duration_ms=0;
        cmd.force=0; break;
    case FUNC_B2:
        cmd.function_id="B2"; cmd.func="B2"; cmd.image="P2"; cmd.image_file="img_blink.png";
        cmd.light="灯光A"; cmd.audio="NONE"; cmd.audio_file="";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=350; cmd.duration_ms=350;
        cmd.force=0; break;
    case FUNC_B3:
        cmd.function_id="B3"; cmd.func="B3"; cmd.image="P3"; cmd.image_file="img_sleep.png";
        cmd.light="灯光A"; cmd.audio="NONE"; cmd.audio_file="";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=0; cmd.duration_ms=0;
        cmd.force=0; break;
    case FUNC_B4_20:
        cmd.function_id="B4"; cmd.func="B4"; cmd.image="P6"; cmd.image_file="img_wait.png";
        cmd.light="灯光A"; cmd.audio="V3"; cmd.audio_file="aud_wait_20.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=0; break;
    case FUNC_B4_40:
        cmd.function_id="B4"; cmd.func="B4"; cmd.image="P6"; cmd.image_file="img_wait.png";
        cmd.light="灯光A"; cmd.audio="V4"; cmd.audio_file="aud_wait_40.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=0; break;
    case FUNC_B4_60:
        cmd.function_id="B4"; cmd.func="B4"; cmd.image="P6"; cmd.image_file="img_wait.png";
        cmd.light="灯光A"; cmd.audio="V5"; cmd.audio_file="aud_wait_60.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=0; break;
    case FUNC_C1_GOOD:
        cmd.function_id="C1"; cmd.func="C1"; cmd.image="P7"; cmd.image_file="img_env.png";
        cmd.light="灯光C"; cmd.audio="V6"; cmd.audio_file="aud_env_good.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=0; break;
    case FUNC_C1_BAD:
        cmd.function_id="C1"; cmd.func="C1"; cmd.image="P7"; cmd.image_file="img_env.png";
        cmd.light="灯光C"; cmd.audio="V7"; cmd.audio_file="aud_env_bad.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=0; break;
    case FUNC_C1_HOT:
        cmd.function_id="C1"; cmd.func="C1"; cmd.image="P7"; cmd.image_file="img_env.png";
        cmd.light="灯光C"; cmd.audio="V8"; cmd.audio_file="aud_env_hot.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=0; break;
    case FUNC_C1_DRY:
        cmd.function_id="C1"; cmd.func="C1"; cmd.image="P7"; cmd.image_file="img_env.png";
        cmd.light="灯光C"; cmd.audio="V9"; cmd.audio_file="aud_env_dry.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=0; break;
    case FUNC_D1:
        cmd.function_id="D1"; cmd.func="D1"; cmd.image="P8"; cmd.image_file="img_fan_on.png";
        cmd.light="灯光B"; cmd.audio="V10"; cmd.audio_file="aud_fan_on.wav";
        cmd.action="fan_on"; cmd.fan="ON"; cmd.hold_ms=2500; cmd.duration_ms=2500;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_D2:
        cmd.function_id="D2"; cmd.func="D2"; cmd.image="P9"; cmd.image_file="img_fan_off.png";
        cmd.light="灯光B"; cmd.audio="V11"; cmd.audio_file="aud_fan_off.wav";
        cmd.action="fan_off"; cmd.fan="OFF"; cmd.hold_ms=2500; cmd.duration_ms=2500;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_E1:
        cmd.function_id="E1"; cmd.func="E1"; cmd.image="P10"; cmd.image_file="img_ai.png";
        cmd.light="灯光E"; cmd.audio="V12"; cmd.audio_file="aud_wakeup.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=1500; cmd.duration_ms=1500;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_E2_THINKING:
        cmd.function_id="E2"; cmd.func="E2"; cmd.image="P10"; cmd.image_file="img_ai.png";
        cmd.light="灯光E"; cmd.audio="V13"; cmd.audio_file="aud_thinking.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=0; cmd.duration_ms=0;
        cmd.force=0; break;
    case FUNC_E2_SPEAKING:
        cmd.function_id="E2"; cmd.func="E2"; cmd.image="P10"; cmd.image_file="img_ai.png";
        cmd.light="灯光E"; cmd.audio="AI_TTS"; cmd.audio_file="";
        cmd.action="none"; cmd.fan="NONE"; cmd.text = text ? text : "";
        cmd.hold_ms=0; cmd.duration_ms=0;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_F1:
        cmd.function_id="F1"; cmd.func="F1"; cmd.image="P10"; cmd.image_file="img_ai.png";
        cmd.light="灯光C"; cmd.audio="V14"; cmd.audio_file="aud_error.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.text = text ? text : "";
        cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_PERSONA_CONFIRM:
        cmd.function_id="B1"; cmd.func="B1"; cmd.image="P1"; cmd.image_file="img_idle.png";
        cmd.light="灯光A"; cmd.audio="V15"; cmd.audio_file="aud_persona_done.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=2000; cmd.duration_ms=2000;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    case FUNC_PERSONA_PREVIEW:
        cmd.function_id="B1"; cmd.func="B1"; cmd.image="P1"; cmd.image_file="img_idle.png";
        cmd.light="灯光A"; cmd.audio="NONE"; cmd.audio_file="";
        cmd.action="none"; cmd.fan="NONE"; cmd.hold_ms=500; cmd.duration_ms=500;
        cmd.force=0; break;
    default:
        cmd.function_id="F1"; cmd.func="F1"; cmd.image="P10"; cmd.image_file="img_ai.png";
        cmd.light="灯光C"; cmd.audio="V14"; cmd.audio_file="aud_error.wav";
        cmd.action="none"; cmd.fan="NONE"; cmd.text="UNKNOWN_FUNC";
        cmd.hold_ms=3000; cmd.duration_ms=3000;
        cmd.force=1; cmd.interrupt_policy="force"; break;
    }
    return cmd;
}

void A_3_5_print_cmd(const expression_cmd_t *cmd)
{
    if (!cmd) return;
    printf("[M3_CMD] function_id=%s func=%s image=%s image_file=%s light=%s "
           "audio=%s audio_file=%s action=%s fan=%s text=\"%s\" "
           "duration=%d hold=%d force=%d policy=%s\n",
           cmd->function_id ? cmd->function_id : "(null)",
           cmd->func ? cmd->func : "(null)",
           cmd->image ? cmd->image : "(null)",
           cmd->image_file ? cmd->image_file : "(null)",
           cmd->light ? cmd->light : "(null)",
           cmd->audio ? cmd->audio : "(null)",
           cmd->audio_file ? cmd->audio_file : "(null)",
           cmd->action ? cmd->action : "(null)",
           cmd->fan ? cmd->fan : "(null)",
           cmd->text ? cmd->text : "",
           cmd->duration_ms, cmd->hold_ms, cmd->force,
           cmd->interrupt_policy ? cmd->interrupt_policy : "(null)");
}
