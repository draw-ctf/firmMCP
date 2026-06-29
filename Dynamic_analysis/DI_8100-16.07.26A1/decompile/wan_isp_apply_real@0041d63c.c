/* 
 * Function: wan_isp_apply_real 
 * Address: 0x41d63c 
 * Callers:  
 * Callees:  
 */

undefined4 wan_isp_apply_real(char *param_1,char *param_2,undefined4 param_3)

{
  int iVar1;
  char acStack_320d8 [102400];
  char acStack_190d8 [102400];
  char acStack_d8 [128];
  char *local_58;
  char *local_54;
  char *local_50;
  undefined *local_4c;
  undefined2 *local_48;
  char *local_44;
  char *local_40;
  undefined2 *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  
  memset(acStack_d8,0,0x80);
  if ((((param_1 != (char *)0x0) && (*param_1 != '\0')) && (param_2 != (char *)0x0)) &&
     (*param_2 != '\0')) {
    local_58 = param_2;
    sprintf(acStack_d8,"%d>>>>0",param_3);
    local_4c = &DAT_0057fdc0;
    local_50 = "";
    local_54 = "1";
    local_48 = &DAT_00584bf0;
    local_34 = "00000000";
    local_44 = local_54;
    local_40 = param_1;
    local_3c = local_48;
    local_38 = local_50;
    local_30 = acStack_d8;
    iVar1 = set_rule_to_kernel(&DAT_0057fdac,&DAT_0057fdc4,&local_58);
    if (iVar1 == 0) {
      sprintf(acStack_320d8,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",local_58,local_54,local_50,local_4c,
              local_48,local_44,local_40,local_3c,local_38,local_34,local_30);
      jhl_parm_get("mrprot",acStack_190d8);
      strcmp(acStack_190d8," ");
      strcat(acStack_190d8,acStack_320d8);
      jhl_parm_set("mrprot",acStack_190d8);
      return 0;
    }
    sprintf(acStack_320d8,"{err:\'%s\'}",&DAT_0057fdc4);
  }
  return 0xffffffff;
}

