/* 
 * Function: tggl_asp 
 * Address: 0x426ee4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x426d7c(tggl_data) 
 */

void tggl_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  undefined2 *puVar5;
  char *__s1;
  int iVar6;
  undefined4 uVar7;
  char local_54a8 [8];
  char local_54a0 [4];
  char local_549c [4];
  char local_5498 [2];
  char local_5496;
  char local_2ca8 [10240];
  undefined *local_4a8;
  char *local_4a4;
  char *local_4a0;
  char *local_49c;
  int local_498;
  undefined4 local_494;
  char *local_490;
  int local_48c;
  undefined4 local_488;
  undefined1 auStack_480 [1024];
  char *local_80;
  int local_7c;
  undefined4 local_78;
  char *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  char *local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined1 *local_58;
  char *local_54;
  undefined2 *local_50;
  undefined4 local_4c;
  int local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  iVar1 = httpd_get_parm(param_1,"name");
  local_48 = 0;
  local_44 = httpd_get_parm(param_1,"en");
  local_40 = httpd_get_parm(param_1,"ip_type");
  pcVar2 = (char *)httpd_get_parm(param_1,"tdata");
  local_3c = httpd_get_parm(param_1,"url_type");
  local_38 = httpd_get_parm(param_1,"udata");
  pcVar3 = (char *)httpd_get_parm(param_1,"log");
  local_34 = httpd_get_parm(param_1,"time");
  local_30 = httpd_get_parm(param_1,"times");
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_00580d08);
  puVar5 = (undefined2 *)httpd_get_parm(param_1,"show_time");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
       (iVar6 = strcmp(__s1,"del"), iVar6 != 0)) && (iVar6 = strcmp(__s1,"def"), iVar6 != 0)))) {
    uVar7 = 0x11;
    local_5498[0] = '}';
    local_5498[1] = '\0';
    local_54a8[4] = 'r';
    local_54a8[5] = '\"';
    local_54a8[6] = ':';
    local_54a8[7] = '\"';
    local_54a0[0] = 'n';
    local_54a0[1] = 'o';
    local_54a0[2] = 't';
    local_54a0[3] = ' ';
    local_549c[0] = 'o';
    local_549c[1] = 'p';
    local_549c[2] = 't';
    local_549c[3] = '\"';
    goto LAB_00427350;
  }
  iVar6 = strcmp(__s1,"def");
  if (iVar6 == 0) {
    local_498 = httpd_get_parm(param_1,"mode");
    if (local_498 != 0) {
      nvram_set("msg_mode",local_498);
      local_4a0 = "mode";
      local_4a8 = &DAT_00487798;
      local_4a4 = "msg";
      local_49c = "set";
      local_494 = 0;
      _eval(&local_4a8,0,0,0);
      jhl_parm_commit();
      goto LAB_00427290;
    }
    pcVar2 = "{\"err\":\"not mode\"}";
  }
  else {
    if (iVar1 != 0) {
      iVar6 = strcmp(__s1,"del");
      if ((iVar6 == 0) || (iVar6 = strcmp(__s1,"mod"), iVar6 == 0)) {
        local_490 = "tg_del.sh";
        local_488 = 0;
        local_48c = iVar1;
        _eval(&local_490,0,0,0);
        jhl_parm_get("tgAll",local_54a8,0x2800);
        iVar6 = nvparm_del_str(local_54a8,0x3c,10,iVar1,0x7c,0,local_2ca8);
        if (iVar6 != 0) {
          local_48 = 1;
        }
      }
      iVar6 = strcmp(__s1,"add");
      if ((iVar6 == 0) || (iVar6 = strcmp(__s1,"mod"), iVar6 == 0)) {
        memset(auStack_480,0,0x400);
        if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
          pcVar3 = "0";
        }
        if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
          pcVar2 = "not";
        }
        if (pcVar4 == (char *)0x0) {
          pcVar4 = "";
        }
        if (puVar5 == (undefined2 *)0x0) {
          puVar5 = &DAT_00584bf0;
        }
        local_80 = "tg_add.sh";
        local_70 = local_30;
        local_78 = local_44;
        local_64 = local_3c;
        local_6c = local_40;
        local_5c = local_34;
        local_60 = local_38;
        local_4c = 0;
        local_7c = iVar1;
        local_74 = pcVar3;
        local_68 = pcVar2;
        local_58 = auStack_480;
        local_54 = pcVar4;
        local_50 = puVar5;
        _eval(&local_80,0,0,0);
        sprintf(local_54a8,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",iVar1,local_44,pcVar3,local_34,
                local_40,pcVar2,local_3c,local_38,local_30,pcVar4,puVar5);
        if (local_48 != 0) {
          strcat(local_2ca8,local_54a8);
          goto LAB_00427258;
        }
        jhl_parm_get("tgAll",local_2ca8,0x2800);
        iVar1 = strcmp(local_2ca8," ");
        if (iVar1 == 0) {
          local_2ca8[0] = '\0';
        }
        strcat(local_2ca8,local_54a8);
      }
      else {
LAB_00427258:
        if (local_48 == 0) goto LAB_00427290;
      }
      jhl_parm_set("tgAll",local_2ca8);
      jhl_parm_commit();
LAB_00427290:
      tggl_data(param_1);
      return;
    }
    pcVar2 = "{\"err\":\"not name\"}";
  }
  local_5496 = '\0';
  uVar7 = 0x12;
  local_54a8._4_4_ = *(undefined4 *)(pcVar2 + 4);
  local_54a0 = *(char (*) [4])(pcVar2 + 8);
  local_549c = *(char (*) [4])(pcVar2 + 0xc);
  local_5498 = *(char (*) [2])(pcVar2 + 0x10);
LAB_00427350:
  builtin_strncpy(local_54a8,"{\"er",4);
  httpd_cgi_ret(param_1,local_54a8,uVar7,4);
  return;
}

