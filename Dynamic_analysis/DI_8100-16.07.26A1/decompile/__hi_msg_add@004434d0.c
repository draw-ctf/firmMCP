/* 
 * Function: __hi_msg_add 
 * Address: 0x4434d0 
 * Callers: 0x443624(hi_msg_set) 
 * Callees: 0x443410(__hi_msg_alloc), 0x443490(__hi_msg_find) 
 */

undefined4 __hi_msg_add(undefined4 param_1,char *param_2)

{
  undefined4 *puVar1;
  size_t __n;
  
  puVar1 = (undefined4 *)__hi_msg_find();
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)__hi_msg_alloc();
    if (puVar1 == (undefined4 *)0x0) {
      return 0xffffffff;
    }
    puVar1[2] = param_1;
    *puVar1 = hi_msg_list;
    *(undefined4 **)(hi_msg_list + 4) = puVar1;
    hi_msg_list = (undefined *)puVar1;
    puVar1[1] = &hi_msg_list;
  }
  __n = strlen(param_2);
  if (0x1fe < (int)__n) {
    __n = 0x1fe;
  }
  strncpy((char *)(puVar1 + 4),param_2,__n);
  *(short *)(puVar1 + 3) = (short)__n;
  return 0;
}

