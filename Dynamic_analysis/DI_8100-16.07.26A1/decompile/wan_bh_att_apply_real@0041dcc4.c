/* 
 * Function: wan_bh_att_apply_real 
 * Address: 0x41dcc4 
 * Callers:  
 * Callees:  
 */

undefined4 wan_bh_att_apply_real(char *param_1,char *param_2,undefined4 param_3)

{
  bool bVar1;
  int iVar2;
  char acStack_32060 [102400];
  char acStack_19060 [102400];
  char *local_60;
  char *local_5c;
  char *local_58;
  undefined *local_54;
  undefined2 *local_50;
  undefined *local_4c;
  char *local_48;
  undefined2 *local_44;
  char *local_40;
  undefined4 local_3c;
  char *local_38;
  
  bVar1 = false;
  if ((param_2 == (char *)0x0) || (*param_2 == '\0')) {
    return 0xffffffff;
  }
  local_60 = param_2;
  iVar2 = set_rule_to_kernel(&DAT_0057fdac,&DAT_0057fda8,&local_60);
  if (iVar2 == 0) {
    jhl_parm_get("mrprot",acStack_32060,0x19000);
    iVar2 = nvparm_del_str(acStack_32060,0x3c,0xd,local_60,0x7c,0,acStack_19060);
    bVar1 = iVar2 != 0;
  }
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    local_5c = "1";
    local_58 = "";
    local_50 = &DAT_00584bf0;
    local_54 = &DAT_0057fdc0;
    local_4c = &DAT_00584384;
    local_48 = param_1;
    local_44 = local_50;
    local_40 = local_58;
    local_3c = param_3;
    local_38 = local_58;
    iVar2 = set_rule_to_kernel(&DAT_0057fdac,&DAT_0057fdc4,&local_60);
    if (iVar2 == 0) {
      sprintf(acStack_32060,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",local_60,local_5c,local_58,local_54,
              local_50,local_4c,local_48,local_44,local_40,local_3c,local_38);
      if (!bVar1) {
        jhl_parm_get("mrprot",acStack_19060);
        strcmp(acStack_19060," ");
        strcat(acStack_19060,acStack_32060);
        goto LAB_0041ddb4;
      }
      strcat(acStack_19060,acStack_32060);
    }
    else {
      sprintf(acStack_32060,"{err:\'%s\'}",&DAT_0057fdc4);
    }
  }
  if (!bVar1) {
    return 0;
  }
LAB_0041ddb4:
  jhl_parm_set("mrprot",acStack_19060);
  return 0;
}

