/* 
 * Function: chk_qq_data 
 * Address: 0x467e1c 
 * Callers: 0x4680c0(chk_qq_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void chk_qq_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  undefined2 *puVar2;
  int iVar3;
  DIR *__dirp;
  dirent *pdVar4;
  int iVar5;
  int iVar6;
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [2];
  char local_7a;
  
  __s = (char *)mem_malloc(0x19000);
  iVar6 = 1;
  if (__s == (char *)0x0) {
    local_90[0] = '{';
    local_90[1] = 'e';
    local_90[2] = 'r';
    local_90[3] = 'r';
    local_8c[0] = ':';
    local_8c[1] = '\'';
    local_8c[2] = 'm';
    local_8c[3] = 'e';
    local_84[0] = 'l';
    local_84[1] = 'l';
    local_84[2] = 'o';
    local_84[3] = 'c';
    local_7a = '\0';
    local_88[0] = 'm';
    local_88[1] = '_';
    local_88[2] = 'm';
    local_88[3] = 'a';
    local_80[0] = ' ';
    local_80[1] = 'e';
    local_80[2] = 'r';
    local_80[3] = 'r';
    local_7c[0] = '\'';
    local_7c[1] = '}';
    httpd_cgi_ret(param_1,local_90,0x16,4);
    return;
  }
  pcVar1 = (char *)nvram_get("chkqq_qq");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  puVar2 = (undefined2 *)nvram_get("chkqq_act");
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = &DAT_00584bf0;
  }
  iVar3 = sprintf(__s,"{act:%s,qq:\'%s\',mode:\'",puVar2,pcVar1);
  __dirp = opendir("/proc/wys_pg2/ids");
  if (__dirp != (DIR *)0x0) {
    while (pdVar4 = readdir(__dirp), pdVar4 != (dirent *)0x0) {
      while ((pdVar4->d_name[0] != '.' && (iVar5 = memcmp(pdVar4->d_name,"WEBQQ",5), iVar5 != 0))) {
        pcVar1 = "%s";
        if (iVar6 != 1) {
          pcVar1 = ">%s";
        }
        iVar6 = iVar6 + 1;
        iVar5 = sprintf(__s + iVar3,pcVar1,pdVar4->d_name);
        iVar3 = iVar3 + iVar5;
        pdVar4 = readdir(__dirp);
        if (pdVar4 == (dirent *)0x0) goto LAB_00467fa8;
      }
    }
LAB_00467fa8:
    closedir(__dirp);
  }
  pcVar1 = __s + iVar3;
  *pcVar1 = '\'';
  pcVar1[2] = '\0';
  pcVar1[1] = '}';
  httpd_cgi_ret(param_1,__s,iVar3 + 2,8);
  return;
}

