/* 
 * Function: search_str 
 * Address: 0x457198 
 * Callers: 0x457258(usb_upload_do_rcv) 
 * Callees:  
 */

void * search_str(void *param_1,int param_2,void *param_3,size_t param_4)

{
  int iVar1;
  int iVar2;
  
  if (param_4 != 0) {
    iVar2 = 0;
    if (0 < (int)(param_2 - param_4)) {
      do {
        iVar1 = memcmp(param_1,param_3,param_4);
        iVar2 = iVar2 + 1;
        if (iVar1 == 0) {
          return param_1;
        }
        param_1 = (void *)((int)param_1 + 1);
      } while (iVar2 < (int)(param_2 - param_4));
    }
  }
  return (void *)0x0;
}

