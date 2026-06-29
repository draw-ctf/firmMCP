/* 
 * Function: FUN_00438cd8 
 * Address: 0x438cd8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00438cd8(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char acStack_2778 [5000];
  char local_13f0 [5000];
  undefined4 local_68;
  char *local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined *local_48;
  undefined4 local_44;
  char *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  memset(local_13f0,0,5000);
  iVar6 = 0;
  pcVar1 = (char *)httpd_get_parm(param_1,"all");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  local_48 = PTR_s_yyxz_clean_sh_005d4840;
  local_44 = DAT_005d4844;
  _eval(&local_48,0,0,0);
  if ((pcVar1 != (char *)0x0) && (*pcVar1 != '\0')) {
    do {
      pcVar2 = strchr(pcVar1,0x3c);
      if (pcVar2 != (char *)0x0) {
        *pcVar2 = '\0';
        pcVar2 = pcVar2 + 1;
      }
      iVar3 = split_string(pcVar1,0x7c,&local_68,5);
      pcVar1 = local_64;
      if (iVar3 == 5) {
        iVar3 = strcmp(local_64,"ON");
        if (iVar3 == 0) {
          local_2c = 0;
          local_3c = local_68;
          local_38 = local_60;
          local_34 = local_5c;
          local_30 = local_58;
          local_40 = "yyxz_add.sh";
          _eval(&local_40,0,0,0);
          pcVar1 = local_64;
        }
        iVar3 = sprintf(local_13f0 + iVar6,"%s|%s|%s|%s|%s<",local_68,pcVar1,local_60,local_5c,
                        local_58);
        iVar6 = iVar6 + iVar3;
      }
    } while ((pcVar2 != (char *)0x0) && (pcVar1 = pcVar2, *pcVar2 != '\0'));
  }
  if (local_13f0[0] == '\0') {
    local_13f0[0] = ' ';
  }
  nvram_set(&DAT_0058360c,local_13f0);
  jhl_parm_commit();
  uVar4 = snprintf(acStack_2778,5000,"{all:\'%s\'}",local_13f0);
  uVar5 = 4999;
  if (uVar4 < 5000) {
    uVar5 = uVar4;
  }
  httpd_cgi_ret(param_1,acStack_2778,uVar5,4);
  return;
}

