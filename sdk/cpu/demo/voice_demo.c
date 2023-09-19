#include "decode/decode.h"
#include "decode/voice.h"

//音频文件播放测试demo
void voice_test_demo(void)
{
    printf("\n***** VOICE module test begin *****\n");

    decode_init();

    app_play_set_and_begin();

    /* make_voice_list_and_play(80, 90, 120);	 */
}
