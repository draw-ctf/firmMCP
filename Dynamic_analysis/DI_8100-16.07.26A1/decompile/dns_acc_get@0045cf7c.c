/* 
 * Function: dns_acc_get 
 * Address: 0x45cf7c 
 * Callers: 0x45d390(FUN_0045d390) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int dns_acc_get(char *param_1,size_t param_2)

{
  undefined4 *__s;
  int iVar1;
  int iVar2;
  char *__s_00;
  undefined4 *puVar3;
  int iVar4;
  
  __s = (undefined4 *)mem_malloc(0x19000);
  iVar4 = 0;
  if (__s != (undefined4 *)0x0) {
    memset(__s,0,0x19000);
    *__s = 4;
    __s[3] = 10;
    __s[1] = 0x19000;
    iVar1 = jianhl_order_opt_fun(__s,0x19000);
    if (iVar1 == 0) {
      memset(param_1,0,param_2);
      puVar3 = __s + 4;
      iVar1 = 0;
      if (0 < (int)__s[2]) {
        __s_00 = param_1;
        do {
          iVar2 = sprintf(__s_00,"%s<",puVar3);
          iVar4 = iVar4 + iVar2;
          iVar1 = iVar1 + 1;
          puVar3 = puVar3 + 0x20;
          __s_00 = param_1 + iVar4;
          if ((int)(param_2 - 0x32) < iVar4) break;
        } while (iVar1 < (int)__s[2]);
      }
    }
    mem_free(__s);
  }
  return iVar4;
}

