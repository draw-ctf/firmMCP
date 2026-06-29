/* 
 * Function: thdbase_asp 
 * Address: 0x45318c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x453028(thdbase_data) 
 */

void thdbase_asp(undefined4 param_1)

{
  char *__s1;
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  char local_2810 [16];
  char local_2800 [4];
  char local_27fc [10220];
  
  __s1 = (char *)httpd_get_parm(param_1,"type");
  pcVar1 = (char *)httpd_get_parm(param_1,"ips");
  if (__s1 == (char *)0x0) {
    uVar3 = 0x13;
    local_2800[0] = '!';
    local_2800[1] = '\"';
    local_2800[2] = '}';
    local_2800[3] = '\0';
    local_2810[0xc] = ' ';
    local_2810[0xd] = 'n';
    local_2810[0xe] = 'o';
    local_2810[0xf] = 't';
LAB_00453310:
    builtin_strncpy(local_2810,"{\"err\":\"type",0xc);
    httpd_cgi_ret(param_1,local_2810,uVar3,4);
    return;
  }
  iVar2 = strcmp(__s1,"0");
  if (iVar2 != 0) {
    iVar2 = strcmp(__s1,"1");
    if (iVar2 != 0) {
      iVar2 = strcmp(__s1,"2");
      if (iVar2 != 0) {
        uVar3 = 0x15;
        local_27fc[0] = '}';
        local_27fc[1] = '\0';
        local_2810[0xc] = ' ';
        local_2810[0xd] = 'e';
        local_2810[0xe] = 'r';
        local_2810[0xf] = 'r';
        local_2800[0] = 'o';
        local_2800[1] = 'r';
        local_2800[2] = '!';
        local_2800[3] = '\"';
        goto LAB_00453310;
      }
    }
  }
  if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
    pcVar1 = "not";
  }
  nvram_set("fbr_type",__s1);
  nvram_set("fbr_ips",pcVar1);
  start_fbr();
  jhl_parm_commit();
  thdbase_data(param_1);
  return;
}

