/* 
 * Function: web_keyword_asp 
 * Address: 0x472664 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40cd8c(httpd_get_parm_uncode), 0x40f5f4(httpd_cgi_ret), 0x47250c(web_keyword_data) 
 */

void web_keyword_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *__s1;
  int iVar4;
  char *pcVar5;
  char *__src;
  int iStack_32850;
  char *pcStack_3284c;
  char *pcStack_32848;
  char *pcStack_32844;
  char *pcStack_32840;
  char *pcStack_3283c;
  char *pcStack_32838;
  char acStack_32830 [4];
  char acStack_3282c [4];
  char acStack_32828 [4];
  char acStack_32824 [4];
  char acStack_32820 [2];
  char cStack_3281e;
  char acStack_19830 [102400];
  char acStack_830 [1024];
  char acStack_430 [1024];
  int local_30;
  
  iVar1 = httpd_get_parm(param_1,"name");
  local_30 = 0;
  pcVar2 = (char *)httpd_get_parm(param_1,"en");
  pcVar3 = (char *)httpd_get_parm(param_1,"time");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar4 = strcmp(__s1,"add"), iVar4 != 0 && (iVar4 = strcmp(__s1,"mod"), iVar4 != 0)) &&
       (iVar4 = strcmp(__s1,"del"), iVar4 != 0)) &&
      ((iVar4 = strcmp(__s1,"def"), iVar4 != 0 && (iVar4 = strcmp(__s1,"delall"), iVar4 != 0)))))) {
    iVar1 = 0xf;
    acStack_32830[0] = '{';
    acStack_32830[1] = 'e';
    acStack_32830[2] = 'r';
    acStack_32830[3] = 'r';
    acStack_32824[0] = 't';
    acStack_32824[1] = '\'';
    acStack_32824[2] = '}';
    acStack_32824[3] = '\0';
    acStack_3282c[0] = ':';
    acStack_3282c[1] = '\'';
    acStack_3282c[2] = 'n';
    acStack_3282c[3] = 'o';
    acStack_32828[0] = 't';
    acStack_32828[1] = ' ';
    acStack_32828[2] = 'o';
    acStack_32828[3] = 'p';
    goto LAB_00472b10;
  }
  iVar4 = strcmp(__s1,"def");
  if (iVar4 == 0) {
    pcVar2 = (char *)httpd_get_parm(param_1,&DAT_00580634);
    pcVar3 = (char *)httpd_get_parm(param_1,"log");
    pcVar5 = (char *)httpd_get_parm(param_1,"block");
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "0";
    }
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "0";
    }
    if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
      pcVar5 = "1";
    }
    jhl_parm_set("web_keyword_defact",pcVar2);
    jhl_parm_set("web_keyword_deflog",pcVar3);
    jhl_parm_set("web_keyword_block",pcVar5);
    set_web_keyword_to_kernel(__s1,&iStack_32850);
    jhl_parm_commit();
    goto LAB_00472a30;
  }
  iVar4 = strcmp(__s1,"delall");
  if (iVar4 == 0) {
    iVar1 = set_web_keyword_to_kernel(__s1,&iStack_32850);
    if (iVar1 != 0) goto LAB_00472a30;
  }
  else {
    if (iVar1 == 0) {
      iVar1 = 0x12;
      acStack_32830[0] = '{';
      acStack_32830[1] = '\"';
      acStack_32830[2] = 'e';
      acStack_32830[3] = 'r';
      cStack_3281e = '\0';
      acStack_3282c[0] = 'r';
      acStack_3282c[1] = '\"';
      acStack_3282c[2] = ':';
      acStack_3282c[3] = '\"';
      acStack_32828[0] = 'n';
      acStack_32828[1] = 'o';
      acStack_32828[2] = 't';
      acStack_32828[3] = ' ';
      acStack_32824[0] = 'n';
      acStack_32824[1] = 'a';
      acStack_32824[2] = 'm';
      acStack_32824[3] = 'e';
      acStack_32820[0] = '\"';
      acStack_32820[1] = '}';
LAB_00472b10:
      httpd_cgi_ret(param_1,acStack_32830,iVar1,4);
      return;
    }
    iStack_32850 = iVar1;
    iVar4 = strcmp(__s1,"del");
    if ((iVar4 == 0) || (iVar4 = strcmp(__s1,"mod"), iVar4 == 0)) {
      jhl_parm_get("web_keyword_all",acStack_32830,0x19000);
      iVar4 = nvparm_get_str(acStack_32830,0x3c,9,iVar1,0x7c,0,&iStack_32850);
      if (iVar4 != 0) {
        iVar4 = set_web_keyword_to_kernel(&DAT_0057fda8,&iStack_32850);
        if (iVar4 != 0) {
          iVar1 = sprintf(acStack_32830,"{\"err\":\"%s\"}",__s1);
          goto LAB_00472b10;
        }
        jhl_parm_get("web_keyword_all",acStack_32830,0x19000);
        iVar1 = nvparm_del_str(acStack_32830,0x3c,9,iVar1,0x7c,0,acStack_19830);
        if (iVar1 != 0) {
          local_30 = 1;
        }
      }
    }
    iVar1 = strcmp(__s1,"add");
    if ((iVar1 == 0) || (iVar1 = strcmp(__s1,"mod"), iVar1 == 0)) {
      memset(acStack_830,0,0x400);
      memset(acStack_430,0,0x400);
      pcVar5 = (char *)httpd_get_parm_uncode(param_1,"mem_gb2312");
      if (pcVar5 != (char *)0x0) {
        strncpy(acStack_830,pcVar5,0x400);
      }
      pcVar5 = (char *)httpd_get_parm(param_1,"mem_gb2312");
      __src = (char *)httpd_get_parm_uncode(param_1,"mem_utf8");
      if (__src != (char *)0x0) {
        strncpy(acStack_430,__src,0x400);
      }
      pcStack_32840 = (char *)httpd_get_parm(param_1,"mem_utf8");
      if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
        pcVar2 = "1";
      }
      if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
        pcVar5 = "";
      }
      if ((pcStack_32840 == (char *)0x0) || (*pcStack_32840 == '\0')) {
        pcStack_32840 = "";
      }
      pcStack_32844 = acStack_830;
      pcStack_3283c = acStack_430;
      if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
        pcVar3 = "OFF";
      }
      pcStack_3284c = pcVar2;
      pcStack_32848 = pcVar5;
      pcStack_32838 = pcVar3;
      iVar1 = set_web_keyword_to_kernel(&DAT_0057fdc4,&iStack_32850);
      if (iVar1 != 0) {
        iVar1 = sprintf(acStack_32830,"{\"err\":\"%s\"}",__s1);
        goto LAB_00472b10;
      }
      sprintf(acStack_32830,"%s|%s|%s|%s|%s|%s|%s<",iStack_32850,pcStack_3284c,pcStack_32848,
              pcStack_32844,pcStack_32840,pcStack_3283c,pcStack_32838);
      if (local_30 == 0) {
        jhl_parm_get("web_keyword_all",acStack_19830,0x19000);
        strcmp(acStack_19830," ");
        strcat(acStack_19830,acStack_32830);
        goto LAB_004729f4;
      }
      strcat(acStack_19830,acStack_32830);
    }
    if (local_30 == 0) goto LAB_00472a30;
  }
LAB_004729f4:
  jhl_parm_set("web_keyword_all",acStack_19830);
  jhl_parm_commit();
LAB_00472a30:
  web_keyword_data(param_1);
  return;
}

