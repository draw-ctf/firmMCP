/* 
 * Function: FUN_00465938 
 * Address: 0x465938 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4657e0(homepage_push_data) 
 */

void FUN_00465938(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  undefined4 uVar7;
  char local_848 [8];
  char local_840 [4];
  uint3 local_83c;
  char cStack_839;
  char local_838;
  undefined *local_48;
  undefined4 local_44;
  char *local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  
  memset(local_848,0,0x800);
  iVar1 = httpd_get_parm(param_1,"en");
  iVar2 = httpd_get_parm(param_1,"log");
  iVar3 = httpd_get_parm(param_1,"ips");
  iVar4 = httpd_get_parm(param_1,"url");
  iVar5 = httpd_get_parm(param_1,"time");
  if (iVar1 == 0) {
    pcVar6 = "{err:\'not en\'}";
LAB_00465bc8:
    uVar7 = 0xe;
    local_848._4_4_ = *(undefined4 *)(pcVar6 + 4);
    local_840 = *(char (*) [4])(pcVar6 + 8);
    local_83c._2_1_ = '\0';
    local_83c._0_2_ = *(ushort *)(pcVar6 + 0xc);
  }
  else {
    if (iVar2 == 0) {
      pcVar6 = "{err:\'not name\'}";
    }
    else {
      if (iVar3 == 0) {
        pcVar6 = "{err:\'not ip\'}";
        goto LAB_00465bc8;
      }
      if (iVar4 == 0) {
        uVar7 = 0xf;
        local_83c._0_1_ = 'l';
        local_83c._1_1_ = '\'';
        local_83c._2_1_ = '}';
        cStack_839 = '\0';
        local_848[4] = ':';
        local_848[5] = '\'';
        local_848[6] = 'n';
        local_848[7] = 'o';
        local_840[0] = 't';
        local_840[1] = ' ';
        local_840[2] = 'u';
        local_840[3] = 'r';
        goto LAB_00465b70;
      }
      if (iVar5 != 0) {
        local_44 = DAT_005d4ab0;
        local_48 = PTR_s_home_page_del_sh_005d4aac;
        _eval(&local_48,0,0,0);
        local_40 = "home_page_add.sh";
        local_28 = 0;
        local_3c = iVar1;
        local_38 = iVar2;
        local_34 = iVar4;
        local_30 = iVar3;
        local_2c = iVar5;
        _eval(&local_40,0,0,0);
        snprintf(local_848,0x800,"%s|%s|%s|%s|%s",iVar1,iVar2,iVar3,iVar4,iVar5);
        nvram_set("homepage_push_new",local_848);
        jhl_parm_commit();
        homepage_push_data(param_1);
        return;
      }
      pcVar6 = "{err:\'not time\'}";
    }
    local_838 = '\0';
    uVar7 = 0x10;
    local_848._4_4_ = *(undefined4 *)(pcVar6 + 4);
    local_840 = *(char (*) [4])(pcVar6 + 8);
    _local_83c = *(undefined4 *)(pcVar6 + 0xc);
  }
LAB_00465b70:
  builtin_strncpy(local_848,"{err",4);
  httpd_cgi_ret(param_1,local_848,uVar7,4);
  return;
}

