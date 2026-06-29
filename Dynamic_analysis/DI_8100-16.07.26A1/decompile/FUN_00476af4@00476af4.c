/* 
 * Function: FUN_00476af4 
 * Address: 0x476af4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void FUN_00476af4(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *__s;
  char *__s1;
  int iVar5;
  char *pcVar6;
  undefined4 uVar7;
  char acStack_190 [64];
  char local_150 [4];
  char local_14c [4];
  uint local_148;
  char local_144 [4];
  char local_140 [4];
  char local_13c [2];
  char local_13a;
  char *local_50;
  char *local_4c;
  undefined2 *local_48;
  char *local_44;
  undefined *local_40;
  char *local_3c;
  char *local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  memset(acStack_190,0,0x40);
  bVar1 = false;
  pcVar2 = (char *)httpd_get_parm(param_1,"down_en");
  pcVar3 = (char *)httpd_get_parm(param_1,"video_en");
  pcVar4 = (char *)httpd_get_parm(param_1,"web_en");
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    local_150[0] = '{';
    local_150[1] = 'e';
    local_150[2] = 'r';
    local_150[3] = 'r';
    local_14c[0] = ':';
    local_14c[1] = '\'';
    local_14c[2] = 'm';
    local_14c[3] = 'e';
    local_144[0] = 'l';
    local_144[1] = 'l';
    local_144[2] = 'o';
    local_144[3] = 'c';
    local_140[0] = ' ';
    local_140[1] = 'e';
    local_140[2] = 'r';
    local_140[3] = 'r';
    local_13a = '\0';
    local_148._0_1_ = 'm';
    local_148._1_1_ = '_';
    local_148._2_1_ = 'm';
    local_148._3_1_ = 'a';
    local_13c[0] = '\'';
    local_13c[1] = '}';
    httpd_cgi_ret(param_1,local_150,0x16,4);
    return;
  }
  __s1 = (char *)mem_malloc(0x100000);
  if (__s1 == (char *)0x0) {
    uVar7 = 0x16;
    local_150[0] = '{';
    local_150[1] = 'e';
    local_150[2] = 'r';
    local_150[3] = 'r';
    local_13a = '\0';
    local_14c[0] = ':';
    local_14c[1] = '\'';
    local_14c[2] = 'm';
    local_14c[3] = 'e';
    local_148._0_1_ = 'm';
    local_148._1_1_ = '_';
    local_148._2_1_ = 'm';
    local_148._3_1_ = 'a';
    local_144[0] = 'l';
    local_144[1] = 'l';
    local_144[2] = 'o';
    local_144[3] = 'c';
    local_140[0] = ' ';
    local_140[1] = 'e';
    local_140[2] = 'r';
    local_140[3] = 'r';
    local_13c[0] = '\'';
    local_13c[1] = '}';
  }
  else {
    snprintf(acStack_190,0x40,"%s","xwgl_all");
    if (pcVar2 != (char *)0x0) {
      local_50 = (char *)0x0;
      local_4c = (char *)0x0;
      local_48 = (undefined2 *)0x0;
      local_44 = (char *)0x0;
      local_40 = (undefined *)0x0;
      local_3c = (char *)0x0;
      local_38 = (char *)0x0;
      local_34 = 0;
      local_30 = 0;
      iVar5 = httpd_get_parm(param_1,"down_select");
      pcVar6 = (char *)httpd_get_parm(param_1,"down_shibieID");
      nvram_set("witwon_down_en",pcVar2);
      if (iVar5 != 0) {
        nvram_set("witown_down_select",iVar5);
      }
      if (pcVar6 != (char *)0x0) {
        nvram_set("witwon_down_shibieID",pcVar6);
        local_50 = "down_name";
        if (*pcVar2 == '\0') {
          pcVar2 = "1";
        }
        if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
          pcVar6 = "0";
        }
        local_48 = &DAT_00584bf0;
        local_3c = "1";
        local_40 = &DAT_0057fdc0;
        local_4c = pcVar2;
        local_44 = pcVar6;
        local_38 = local_3c;
        iVar5 = set_xwgl_ref_to_kernel(&DAT_0057fda8,&local_50);
        if (iVar5 == 0) {
          jhl_parm_get(acStack_190,__s,0x100000);
          iVar5 = nvparm_del_str(__s,0x3c,9,local_50,0x7c,0,__s1);
          bVar1 = iVar5 != 0;
        }
        set_xwgl_ref_to_kernel(&DAT_0057fdc4,&local_50);
        sprintf(__s,"%s|%s|%s|%s|%s|%s|%s<",local_50,local_4c,local_48,local_44,local_40,local_3c,
                local_38);
        if (!bVar1) {
          jhl_parm_get(acStack_190,__s1,0x100000);
          iVar5 = strcmp(__s1," ");
          if (iVar5 == 0) {
            *__s1 = '\0';
          }
        }
        strcat(__s1,__s);
        jhl_parm_set(acStack_190,__s1);
      }
    }
    bVar1 = false;
    if (pcVar3 != (char *)0x0) {
      local_50 = (char *)0x0;
      local_4c = (char *)0x0;
      local_48 = (undefined2 *)0x0;
      local_44 = (char *)0x0;
      local_40 = (undefined *)0x0;
      local_3c = (char *)0x0;
      local_38 = (char *)0x0;
      local_34 = 0;
      local_30 = 0;
      iVar5 = httpd_get_parm(param_1,"video_select");
      pcVar2 = (char *)httpd_get_parm(param_1,"video_shibieID");
      nvram_set("witwon_video_en",pcVar3);
      if (iVar5 != 0) {
        nvram_set("witown_video_select",iVar5);
      }
      if (pcVar2 != (char *)0x0) {
        nvram_set("witwon_video_shibieID",pcVar2);
        local_50 = "video_name";
        if (*pcVar3 == '\0') {
          pcVar3 = "1";
        }
        if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
          pcVar2 = "0";
        }
        local_48 = &DAT_00584bf0;
        local_3c = "1";
        local_40 = &DAT_0057fdc0;
        local_4c = pcVar3;
        local_44 = pcVar2;
        local_38 = local_3c;
        iVar5 = set_xwgl_ref_to_kernel(&DAT_0057fda8,&local_50);
        if (iVar5 == 0) {
          jhl_parm_get(acStack_190,__s,0x100000);
          iVar5 = nvparm_del_str(__s,0x3c,9,local_50,0x7c,0,__s1);
          bVar1 = iVar5 != 0;
        }
        set_xwgl_ref_to_kernel(&DAT_0057fdc4,&local_50);
        sprintf(__s,"%s|%s|%s|%s|%s|%s|%s<",local_50,local_4c,local_48,local_44,local_40,local_3c,
                local_38);
        if (!bVar1) {
          jhl_parm_get(acStack_190,__s1,0x100000);
          iVar5 = strcmp(__s1," ");
          if (iVar5 == 0) {
            *__s1 = '\0';
          }
        }
        strcat(__s1,__s);
        jhl_parm_set(acStack_190,__s1);
      }
    }
    bVar1 = false;
    if (pcVar4 != (char *)0x0) {
      local_50 = (char *)0x0;
      local_4c = (char *)0x0;
      local_48 = (undefined2 *)0x0;
      local_44 = (char *)0x0;
      local_40 = (undefined *)0x0;
      local_3c = (char *)0x0;
      local_38 = (char *)0x0;
      local_34 = 0;
      local_30 = 0;
      iVar5 = httpd_get_parm(param_1,"web_select");
      pcVar2 = (char *)httpd_get_parm(param_1,"web_shibieID");
      nvram_set("witwon_web_en",pcVar4);
      if (iVar5 != 0) {
        nvram_set("witown_web_select",iVar5);
      }
      if (pcVar2 != (char *)0x0) {
        nvram_set("witwon_web_shibieID",pcVar2);
        local_50 = "web_name";
        if (*pcVar4 == '\0') {
          pcVar4 = "1";
        }
        if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
          pcVar2 = "0";
        }
        local_48 = &DAT_00584bf0;
        local_3c = "1";
        local_40 = &DAT_0057fdc0;
        local_4c = pcVar4;
        local_44 = pcVar2;
        local_38 = local_3c;
        iVar5 = set_xwgl_ref_to_kernel(&DAT_0057fda8,&local_50);
        if (iVar5 == 0) {
          jhl_parm_get(acStack_190,__s,0x100000);
          iVar5 = nvparm_del_str(__s,0x3c,9,local_50,0x7c,0,__s1);
          bVar1 = iVar5 != 0;
        }
        set_xwgl_ref_to_kernel(&DAT_0057fdc4,&local_50);
        sprintf(__s,"%s|%s|%s|%s|%s|%s|%s<",local_50,local_4c,local_48,local_44,local_40,local_3c,
                local_38);
        if (!bVar1) {
          jhl_parm_get(acStack_190,__s1,0x100000);
          iVar5 = strcmp(__s1," ");
          if (iVar5 == 0) {
            *__s1 = '\0';
          }
        }
        strcat(__s1,__s);
        jhl_parm_set(acStack_190,__s1);
      }
    }
    uVar7 = 8;
    jhl_parm_commit();
    local_150[0] = '{';
    local_150[1] = 'o';
    local_150[2] = 'k';
    local_150[3] = ':';
    local_14c[0] = '\'';
    local_14c[1] = '1';
    local_14c[2] = '\'';
    local_14c[3] = '}';
    local_148 = local_148 & 0xffffff00;
  }
  if (__s != (char *)0x0) {
    mem_free(__s);
  }
  if (__s1 != (char *)0x0) {
    mem_free(__s1);
  }
  httpd_cgi_ret(param_1,local_150,uVar7,4);
  return;
}

