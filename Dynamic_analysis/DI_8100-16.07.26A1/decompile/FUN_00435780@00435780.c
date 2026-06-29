/* 
 * Function: FUN_00435780 
 * Address: 0x435780 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x435704(hictlist_show_data) 
 */

void FUN_00435780(undefined4 param_1)

{
  char *__s2;
  char *__s1;
  int iVar1;
  undefined *local_28;
  char *local_24;
  char *local_20;
  char *local_1c;
  undefined4 local_18;
  
  __s2 = (char *)httpd_get_parm(param_1,"enable");
  if (__s2 != (char *)0x0) {
    __s1 = (char *)nvram_get("hictlist_show_enable");
    if (__s1 != (char *)0x0) {
      iVar1 = strcmp(__s1,__s2);
      if (iVar1 == 0) goto LAB_004357fc;
    }
    local_28 = &DAT_00487798;
    local_24 = "hictlist_show";
    local_20 = "set";
    local_18 = 0;
    local_1c = __s2;
    _eval(&local_28,0,0,0);
    nvram_set("hictlist_show_enable",__s2);
    jhl_parm_commit_real();
    hictlist_show_data(param_1);
    return;
  }
LAB_004357fc:
  hictlist_show_data(param_1);
  return;
}

