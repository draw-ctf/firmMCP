/* 
 * Function: FUN_0043dadc 
 * Address: 0x43dadc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x43da50(shibie_debug_data) 
 */

void FUN_0043dadc(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined *local_40;
  char *local_3c;
  char *local_38;
  undefined2 *local_34;
  undefined4 local_30;
  undefined *local_28;
  char *local_24;
  char *local_20;
  undefined2 *local_1c;
  undefined4 local_18;
  
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"start");
    if (iVar2 == 0) {
      pcVar1 = "1";
    }
    else {
      pcVar1 = "0";
    }
    nvram_set("shibie_debug",pcVar1);
    pcVar1 = (char *)nvram_get("shibie_debug");
    if (pcVar1 != (char *)0x0) {
      iVar2 = strcmp(pcVar1,"1");
      if (iVar2 == 0) {
        system("rm -rf /tmp/shibie_debug.log");
      }
    }
    local_20 = "shibie_debug";
    local_28 = &DAT_00487798;
    local_24 = "shibie";
    local_34 = (undefined2 *)nvram_get();
    if (local_34 == (undefined2 *)0x0) {
      local_34 = &DAT_00584bf0;
    }
    local_40 = local_28;
    local_3c = local_24;
    local_38 = local_20;
    local_18 = 0;
    local_30 = 0;
    local_1c = local_34;
    _eval(&local_40,0,0,0);
    jhl_parm_commit();
  }
  shibie_debug_data(param_1);
  return;
}

