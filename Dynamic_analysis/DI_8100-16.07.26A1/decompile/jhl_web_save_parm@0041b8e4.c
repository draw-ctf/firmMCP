/* 
 * Function: jhl_web_save_parm 
 * Address: 0x41b8e4 
 * Callers: 0x41bb60(lan_webset) 
 * Callees: 0x40cca0(httpd_get_parm) 
 */

undefined4 jhl_web_save_parm(undefined4 param_1,undefined4 param_2,int param_3)

{
  char *__s1;
  int iVar1;
  char *__s1_00;
  undefined4 uVar2;
  
  __s1 = (char *)httpd_get_parm();
  uVar2 = 0;
  if (((__s1 != (char *)0x0) && (iVar1 = strcmp(__s1,"undefined"), uVar2 = 0, iVar1 != 0)) &&
     ((__s1_00 = (char *)nvram_get(param_2), __s1_00 == (char *)0x0 ||
      (iVar1 = strcmp(__s1_00,__s1), iVar1 != 0)))) {
    if (param_3 == 1) {
      uVar2 = 1;
      nvram_set(param_2,__s1);
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}

