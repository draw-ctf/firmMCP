/* 
 * Function: shibie_group_data 
 * Address: 0x470f5c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void shibie_group_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char acStack_19228 [102400];
  char acStack_228 [256];
  char local_128 [4];
  char local_124 [4];
  char local_120 [2];
  char local_11e;
  char *local_28;
  char *local_24;
  char *local_20;
  undefined4 local_1c;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"id");
  if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
    local_11e = '\0';
    local_124[0] = 'S';
    local_124[1] = 'H';
    local_124[2] = 'I';
    local_124[3] = 'B';
    local_128[0] = 'A';
    local_128[1] = 'L';
    local_128[2] = 'L';
    local_128[3] = '_';
    local_120[0] = 'I';
    local_120[1] = 'E';
    pcVar1 = "all";
  }
  else {
    iVar2 = get_filter_mem(pcVar1,local_128);
    if (iVar2 != 0) goto LAB_00471128;
  }
  snprintf(acStack_228,0x100,"SHIBIE_%s",pcVar1);
  pcVar1 = (char *)nvram_get(acStack_228);
  if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
    local_1c = 0;
    local_28 = "shibie_get.sh";
    local_24 = local_128;
    local_20 = acStack_228;
    _eval(&local_28,0,0,0);
    pcVar1 = (char *)nvram_get(acStack_228);
    if (pcVar1 == (char *)0x0) {
LAB_00471128:
      iVar2 = sprintf(acStack_19228,"{all:\'%s\'}","");
      httpd_cgi_ret(param_1,acStack_19228,iVar2,4);
      return;
    }
  }
  iVar2 = sprintf(acStack_19228,"{all:\'%s\'}",pcVar1);
  httpd_cgi_ret(param_1,acStack_19228,iVar2,4);
  return;
}

