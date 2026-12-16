#define ZAKOWORK_NO_FIELD_B88
#define ZAKO_COMMAND_FIELD_08
/* s19a links the zako command routine from zako10_h.obj (0x800D092C) */
#define s11e_zk11ecom_800D6DDC s10a_800CADC4
/* s19a has no zk11ecom: the command and eye length are the zk19com ones (s19a_800D68B4.c) */
#define ZakoCommand_800DF280 ZAKO14Command
#define ZAKO11E_EYE_LENGTH_800C3904 ZAKO14_EYE_LENGTH
#include "../../../../animal/zako11e/zk11eenemy.c"
