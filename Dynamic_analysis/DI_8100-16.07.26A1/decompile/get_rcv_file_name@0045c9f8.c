/* 
 * Function: get_rcv_file_name 
 * Address: 0x45c9f8 
 * Callers: 0x45cac8(FUN_0045cac8) 
 * Callees:  
 */

size_t get_rcv_file_name(char *param_1,undefined4 param_2,void *param_3,int param_4)

{
  char *pcVar1;
  char *pcVar2;
  size_t __n;
  
  pcVar1 = strstr(param_1,"filename=\"");
  if (pcVar1 != (char *)0x0) {
    pcVar1 = pcVar1 + 10;
    pcVar2 = strchr(pcVar1,0x22);
    __n = (int)pcVar2 - (int)pcVar1;
    if (param_4 <= (int)pcVar2 - (int)pcVar1) {
      __n = param_4 - 1;
    }
    if (pcVar2 != (char *)0x0) {
      memcpy(param_3,pcVar1,__n);
      return __n;
    }
  }
  return 0;
}

