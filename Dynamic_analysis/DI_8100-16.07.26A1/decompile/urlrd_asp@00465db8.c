/* 
 * Function: urlrd_asp 
 * Address: 0x465db8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x465c40(urlrd_data) 
 */

void urlrd_asp(undefined4 param_1)

{
  int iVar1;
  char *__s1;
  char *pcVar2;
  char *__s;
  char *pcVar3;
  char *__s1_00;
  int iVar4;
  size_t sVar5;
  undefined4 uVar6;
  char acStack_32ca8 [102400];
  char acStack_19ca8 [102400];
  undefined1 auStack_ca8 [1024];
  char acStack_8a8 [1024];
  char acStack_4a8 [1024];
  undefined *local_a8;
  undefined4 local_a4;
  char *local_a0;
  int local_9c;
  undefined4 local_98;
  char *local_90;
  int local_8c;
  undefined4 local_88;
  undefined4 local_84;
  char *local_80;
  char *local_7c;
  char *local_78;
  char *local_74;
  char *local_70;
  char *local_6c;
  char *local_68;
  char *local_64;
  char *local_60;
  undefined4 local_5c;
  undefined1 *local_58;
  undefined4 local_54;
  int local_50;
  undefined4 local_4c;
  char *local_48;
  char *local_44;
  undefined4 local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  undefined4 local_2c;
  
  memset(auStack_ca8,0,0x400);
  iVar1 = httpd_get_parm(param_1,"name");
  local_50 = 0;
  local_4c = httpd_get_parm(param_1,"en");
  local_48 = (char *)httpd_get_parm(param_1,"log");
  local_44 = (char *)httpd_get_parm(param_1,"ips");
  local_40 = httpd_get_parm(param_1,"host_flag");
  local_3c = (char *)httpd_get_parm(param_1,&DAT_0048716c);
  local_38 = (char *)httpd_get_parm(param_1,"url_flag");
  local_34 = (char *)httpd_get_parm(param_1,"url");
  __s1 = (char *)httpd_get_parm(param_1,"parm_flag");
  pcVar2 = (char *)httpd_get_parm(param_1,&DAT_00587e6c);
  local_30 = (char *)httpd_get_parm(param_1,"ld_en");
  __s = (char *)httpd_get_parm(param_1,"urlrd");
  local_2c = httpd_get_parm(param_1,"time");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  __s1_00 = (char *)httpd_get_parm(param_1,"isbase64");
  memset(acStack_8a8,0,0x400);
  memset(acStack_4a8,0,0x400);
  if ((pcVar3 == (char *)0x0) ||
     ((((iVar4 = strcmp(pcVar3,"add"), iVar4 != 0 && (iVar4 = strcmp(pcVar3,"mod"), iVar4 != 0)) &&
       (iVar4 = strcmp(pcVar3,"del"), iVar4 != 0)) && (iVar4 = strcmp(pcVar3,"delall"), iVar4 != 0))
     )) {
LAB_00466424:
    uVar6 = 0x11;
    goto LAB_00466368;
  }
  iVar4 = strcmp(pcVar3,"delall");
  if (iVar4 == 0) {
    local_a8 = PTR_s_urlrd_delall_sh_005d4ab4;
    local_a4 = DAT_005d4ab8;
    _eval(&local_a8,0,0,0);
  }
  else {
    if (iVar1 == 0) {
LAB_00466818:
      uVar6 = 0x12;
LAB_00466368:
      httpd_cgi_ret(param_1,acStack_32ca8,uVar6,4);
      return;
    }
    iVar4 = strcmp(pcVar3,"del");
    if ((iVar4 == 0) || (iVar4 = strcmp(pcVar3,"mod"), iVar4 == 0)) {
      local_a0 = "urlrd_del.sh";
      local_98 = 0;
      local_9c = iVar1;
      _eval(&local_a0,0,0,0);
      jhl_parm_get("urlrd",acStack_32ca8,0x19000);
      iVar4 = nvparm_del_str(acStack_32ca8,0x3c,0xd,iVar1,0x7c,0,acStack_19ca8);
      if (iVar4 != 0) {
        local_50 = 1;
      }
    }
    iVar4 = strcmp(pcVar3,"add");
    if ((iVar4 == 0) || (iVar4 = strcmp(pcVar3,"mod"), iVar4 == 0)) {
      if ((local_44 == (char *)0x0) || (*local_44 == '\0')) {
        local_44 = "not";
      }
      if ((local_3c == (char *)0x0) || (*local_3c == '\0')) goto LAB_00466818;
      if ((local_48 == (char *)0x0) || (*local_48 == '\0')) {
        local_48 = "0";
      }
      if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
        local_38 = "0";
      }
      iVar4 = strcmp(local_38,"0");
      if (iVar4 == 0) {
        local_34 = "not";
      }
      else if ((local_34 == (char *)0x0) || (*local_34 == '\0')) goto LAB_00466424;
      if ((__s1 == (char *)0x0) || (*__s1 == '\0')) {
        __s1 = "0";
      }
      pcVar3 = pcVar2;
      if (((pcVar2 != (char *)0x0) && (__s1_00 != (char *)0x0)) &&
         (iVar4 = strcmp(__s1_00,"1"), iVar4 == 0)) {
        sVar5 = strlen(pcVar2);
        pcVar3 = acStack_8a8;
        base64_decode(pcVar2,pcVar3,sVar5);
      }
      iVar4 = strcmp(__s1,"0");
      if (iVar4 == 0) {
        pcVar3 = "not";
      }
      else if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) goto LAB_00466818;
      if ((__s == (char *)0x0) || (*__s == '\0')) {
        uVar6 = 0x13;
        goto LAB_00466368;
      }
      pcVar2 = __s;
      if ((__s1_00 != (char *)0x0) && (iVar4 = strcmp(__s1_00,"1"), iVar4 == 0)) {
        sVar5 = strlen(__s);
        pcVar2 = acStack_4a8;
        base64_decode(__s,pcVar2,sVar5);
      }
      if ((local_30 == (char *)0x0) || (*local_30 == '\0')) {
        __s1 = "0";
      }
      local_90 = "urlrd_add.sh";
      local_58 = auStack_ca8;
      local_88 = local_4c;
      local_84 = local_40;
      local_80 = local_3c;
      local_54 = 0;
      local_7c = local_38;
      local_78 = local_34;
      local_68 = local_30;
      local_64 = local_44;
      local_60 = local_48;
      local_5c = local_2c;
      local_8c = iVar1;
      local_74 = __s1;
      local_70 = pcVar3;
      local_6c = pcVar2;
      _eval(&local_90,0,0,0);
      snprintf(acStack_32ca8,0x19000,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",iVar1,local_4c,
               local_40,local_3c,local_38,local_34,__s1,pcVar3,pcVar2,local_30,local_44,local_48,
               local_2c);
      if (local_50 == 0) {
        jhl_parm_get("urlrd",acStack_19ca8);
        strcmp(acStack_19ca8," ");
        strcat(acStack_19ca8,acStack_32ca8);
        goto LAB_004666d8;
      }
      strcat(acStack_19ca8,acStack_32ca8);
    }
    if (local_50 == 0) goto LAB_0046670c;
  }
LAB_004666d8:
  jhl_parm_set("urlrd",acStack_19ca8);
  jhl_parm_commit();
LAB_0046670c:
  urlrd_data(param_1);
  return;
}

