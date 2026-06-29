/* 
 * Function: upnp_ctrl_asp 
 * Address: 0x425000 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x424f18(upnp_ctrl_file_exists) 
 */

undefined4 upnp_ctrl_asp(int param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  char local_310 [2];
  char local_30e;
  char acStack_110 [256];
  
  pcVar1 = (char *)nvram_get("upnp_enable");
  if ((((pcVar1 != (char *)0x0) && (iVar2 = strcmp(pcVar1,"1"), iVar2 == 0)) &&
      (pcVar1 = (char *)httpd_get_parm(param_1,"remove_ext_proto"), pcVar1 != (char *)0x0)) &&
     (((*pcVar1 != '\0' &&
       (pcVar4 = (char *)httpd_get_parm(param_1,"remove_ext_port"), pcVar4 != (char *)0x0)) &&
      (*pcVar4 != '\0')))) {
    sprintf(acStack_110,"%s %s\n",pcVar1,pcVar4);
    f_write_string("/var/spool/upnp.delete",acStack_110,0,0);
    iVar2 = killall(&DAT_00580824,0x11);
    if (iVar2 == 0) {
      *(undefined4 *)(param_1 + 0x192b0) = 0;
      upnp_ctrl_file_exists(param_1);
      return 0;
    }
  }
  local_310[0] = '{';
  local_310[1] = '}';
  local_30e = '\0';
  uVar3 = httpd_cgi_ret(param_1,local_310,2,4);
  return uVar3;
}

