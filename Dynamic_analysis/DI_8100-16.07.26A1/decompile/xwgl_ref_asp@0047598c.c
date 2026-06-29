/* 
 * Function: xwgl_ref_asp 
 * Address: 0x47598c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x475600(xwgl_ref_data) 
 */

void xwgl_ref_asp(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *__s1;
  char *__s;
  char *__s1_00;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 *puVar11;
  int local_1a8;
  char *local_1a4;
  char *local_1a0;
  char *local_19c;
  char *local_198;
  char *local_194;
  char *local_190;
  char *local_18c;
  undefined4 local_188;
  undefined4 local_184;
  char acStack_180 [64];
  char local_140 [4];
  char local_13c [4];
  char local_138 [4];
  char local_134 [4];
  char local_130 [4];
  char local_12c [4];
  char local_128;
  int local_40;
  int local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  
  local_1a8 = 0;
  local_1a4 = (char *)0x0;
  local_1a0 = (char *)0x0;
  local_19c = (char *)0x0;
  local_198 = (char *)0x0;
  local_194 = (char *)0x0;
  local_190 = (char *)0x0;
  local_18c = (char *)0x0;
  local_188 = 0;
  local_184 = 0;
  memset(acStack_180,0,0x40);
  local_40 = 0;
  local_3c = httpd_get_parm(param_1,"name");
  pcVar1 = (char *)httpd_get_parm(param_1,"en");
  pcVar2 = (char *)httpd_get_parm(param_1,"user_id");
  pcVar3 = (char *)httpd_get_parm(param_1,"shibie_name");
  pcVar4 = (char *)httpd_get_parm(param_1,"time");
  local_38 = (char *)httpd_get_parm(param_1,"act");
  local_34 = (char *)httpd_get_parm(param_1,"log");
  local_30 = (char *)httpd_get_parm(param_1,&DAT_00583508);
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    iVar5 = 0x18;
    local_140[0] = '{';
    local_140[1] = '\"';
    local_140[2] = 'e';
    local_140[3] = 'r';
    local_128 = '\0';
    local_13c[0] = 'r';
    local_13c[1] = '\"';
    local_13c[2] = ':';
    local_13c[3] = '\"';
    local_138[0] = 'm';
    local_138[1] = 'e';
    local_138[2] = 'm';
    local_138[3] = '_';
    local_134[0] = 'm';
    local_134[1] = 'a';
    local_134[2] = 'l';
    local_134[3] = 'l';
    local_130[0] = 'o';
    local_130[1] = 'c';
    local_130[2] = ' ';
    local_130[3] = 'e';
    local_12c[0] = 'r';
    local_12c[1] = 'r';
    local_12c[2] = '\"';
    local_12c[3] = '}';
    goto LAB_00475fb8;
  }
  __s1_00 = (char *)mem_malloc(0x100000);
  if (__s1_00 == (char *)0x0) {
    iVar5 = 0x18;
    local_140[0] = '{';
    local_140[1] = '\"';
    local_140[2] = 'e';
    local_140[3] = 'r';
    local_128 = '\0';
    local_13c[0] = 'r';
    local_13c[1] = '\"';
    local_13c[2] = ':';
    local_13c[3] = '\"';
    local_138[0] = 'm';
    local_138[1] = 'e';
    local_138[2] = 'm';
    local_138[3] = '_';
    local_134[0] = 'm';
    local_134[1] = 'a';
    local_134[2] = 'l';
    local_134[3] = 'l';
    local_130[0] = 'o';
    local_130[1] = 'c';
    local_130[2] = ' ';
    local_130[3] = 'e';
    local_12c[0] = 'r';
    local_12c[1] = 'r';
    local_12c[2] = '\"';
    local_12c[3] = '}';
  }
  else {
    if ((__s1 != (char *)0x0) &&
       ((((iVar5 = strcmp(__s1,"add"), iVar5 == 0 || (iVar5 = strcmp(__s1,"mod"), iVar5 == 0)) ||
         (iVar5 = strcmp(__s1,"del"), iVar5 == 0)) ||
        ((iVar5 = strcmp(__s1,"delall"), iVar5 == 0 || (iVar5 = strcmp(__s1,"def"), iVar5 == 0))))))
    {
      iVar5 = strcmp(__s1,"delall");
      if (iVar5 == 0) {
        iVar5 = set_xwgl_ref_to_kernel(__s1,&local_1a8);
        if (iVar5 == 0) {
          *__s1_00 = '\0';
          goto LAB_00475d7c;
        }
      }
      else {
        iVar5 = strcmp(__s1,"def");
        if (iVar5 == 0) {
          iVar5 = httpd_get_parm(param_1,&DAT_00580634);
          local_1a8 = iVar5;
          iVar6 = set_xwgl_ref_to_kernel(__s1,&local_1a8);
          if (iVar6 == 0) {
            jhl_parm_set("xwgl_def",iVar5);
            jhl_parm_commit();
          }
          goto LAB_00475dcc;
        }
        if (local_3c == 0) {
          iVar5 = 0x12;
          local_140[0] = '{';
          local_140[1] = '\"';
          local_140[2] = 'e';
          local_140[3] = 'r';
          local_13c[0] = 'r';
          local_13c[1] = '\"';
          local_13c[2] = ':';
          local_13c[3] = '\"';
          local_138[0] = 'n';
          local_138[1] = 'o';
          local_138[2] = 't';
          local_138[3] = ' ';
          local_134[0] = 'n';
          local_134[1] = 'a';
          local_134[2] = 'm';
          local_134[3] = 'e';
          local_130[0] = '\"';
          local_130[1] = '}';
          local_130[2] = '\0';
          goto LAB_00475eb0;
        }
        local_1a8 = local_3c;
        snprintf(acStack_180,0x40,"%s","xwgl_all");
        iVar5 = strcmp(__s1,"add");
        if (iVar5 == 0) {
LAB_00475ee0:
          jhl_parm_get(acStack_180,__s1_00,0x100000);
          iVar5 = nvparm_find_str(__s1_00,0x3c,10,local_3c,0x7c,0);
          if (iVar5 != 0) {
            pcVar1 = local_140;
            puVar11 = &DAT_005897b0;
            do {
              uVar7 = *puVar11;
              uVar8 = puVar11[1];
              uVar9 = puVar11[2];
              uVar10 = puVar11[3];
              puVar11 = puVar11 + 4;
              *(undefined4 *)pcVar1 = uVar7;
              *(undefined4 *)(pcVar1 + 4) = uVar8;
              *(undefined4 *)(pcVar1 + 8) = uVar9;
              *(undefined4 *)(pcVar1 + 0xc) = uVar10;
              pcVar1 = pcVar1 + 0x10;
            } while (puVar11 != (undefined4 *)&DAT_005897d0);
            iVar5 = 0x21;
            pcVar1[0] = '}';
            pcVar1[1] = '\0';
            goto LAB_00475eb0;
          }
LAB_00475c0c:
          if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
            pcVar1 = "1";
          }
          if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
            pcVar2 = "";
          }
          if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
            pcVar3 = "0";
          }
          if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
            pcVar4 = "OFF";
          }
          if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
            local_38 = "1";
          }
          local_194 = local_38;
          if ((local_34 == (char *)0x0) || (*local_34 == '\0')) {
            local_34 = "1";
          }
          local_190 = local_34;
          if ((local_30 == (char *)0x0) || (*local_30 == '\0')) {
            local_30 = "1";
          }
          local_18c = local_30;
          local_1a4 = pcVar1;
          local_1a0 = pcVar2;
          local_19c = pcVar3;
          local_198 = pcVar4;
          iVar5 = set_xwgl_ref_to_kernel(__s1,&local_1a8);
          if (iVar5 != 0) {
            iVar5 = sprintf(local_140,"{\"err\":\"%s\"}",__s1);
            goto LAB_00475eb0;
          }
          iVar5 = strcmp(__s1,"mod");
          if (iVar5 == 0) {
            jhl_parm_get(acStack_180,__s,0x100000);
            iVar5 = nvparm_del_str(__s,0x3c,10,local_3c,0x7c,0,__s1_00);
            if (iVar5 != 0) {
              local_40 = 1;
            }
          }
          sprintf(__s,"%s|%s|%s|%s|%s|%s|%s|%s<",local_1a8,local_1a4,local_1a0,local_19c,local_198,
                  local_194,local_190,local_18c);
          if (local_40 == 0) {
            jhl_parm_get(acStack_180,__s1_00,0x100000);
            iVar5 = strcmp(__s1_00," ");
            if (iVar5 == 0) {
              *__s1_00 = '\0';
            }
            strcat(__s1_00,__s);
            local_40 = 1;
          }
          else {
            strcat(__s1_00,__s);
          }
        }
        else {
          iVar6 = strcmp(__s1,"mod");
          if (iVar6 == 0) {
            if (iVar5 == 0) goto LAB_00475ee0;
            goto LAB_00475c0c;
          }
        }
        iVar5 = strcmp(__s1,"del");
        if ((iVar5 == 0) && (iVar5 = set_xwgl_ref_to_kernel(__s1,&local_1a8), iVar5 == 0)) {
          jhl_parm_get(acStack_180,__s,0x100000);
          iVar5 = nvparm_del_str(__s,0x3c,10,local_3c,0x7c,0,__s1_00);
          if (iVar5 != 0) goto LAB_00475d7c;
        }
        if (local_40 != 0) {
LAB_00475d7c:
          jhl_parm_set("xwgl_all",__s1_00);
          jhl_parm_commit();
        }
      }
      if (__s != (char *)0x0) {
        mem_free(__s);
      }
      if (__s1_00 != (char *)0x0) {
        mem_free(__s1_00);
      }
LAB_00475dcc:
      xwgl_ref_data(param_1);
      return;
    }
    iVar5 = 0x11;
    local_140[0] = '{';
    local_140[1] = '\"';
    local_140[2] = 'e';
    local_140[3] = 'r';
    local_13c[0] = 'r';
    local_13c[1] = '\"';
    local_13c[2] = ':';
    local_13c[3] = '\"';
    local_138[0] = 'n';
    local_138[1] = 'o';
    local_138[2] = 't';
    local_138[3] = ' ';
    local_134[0] = 'o';
    local_134[1] = 'p';
    local_134[2] = 't';
    local_134[3] = '\"';
    local_130[0] = '}';
    local_130[1] = '\0';
  }
LAB_00475eb0:
  if (__s != (char *)0x0) {
    mem_free(__s);
  }
  if (__s1_00 != (char *)0x0) {
    mem_free(__s1_00);
  }
LAB_00475fb8:
  httpd_cgi_ret(param_1,local_140,iVar5,4);
  return;
}

