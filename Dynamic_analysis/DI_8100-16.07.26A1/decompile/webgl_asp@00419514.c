/* 
 * Function: webgl_asp 
 * Address: 0x419514 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413264(jhl_httpd_reset_user), 0x42b880(jhl_gl_restart_jhttpd), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void webgl_asp(undefined4 param_1)

{
  int iVar1;
  char *__s2;
  char *pcVar2;
  char *pcVar3;
  char *__s1;
  undefined4 uVar4;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined1 local_204;
  
  httpd_get_parm(param_1,"exec_service");
  iVar1 = save_variables(param_1,0);
  if (iVar1 == 0) {
    uVar4 = resmsg_get();
    iVar1 = sprintf((char *)&local_218,"{\"ret\":\"1\",\"msg\":\"%s\"}",uVar4);
  }
  else {
    __s2 = (char *)httpd_get_parm(param_1,"http_lanport");
    if (((__s2 != (char *)0x0) &&
        (pcVar2 = (char *)nvram_get("http_lanport"), pcVar2 != (char *)0x0)) &&
       (iVar1 = strcmp(pcVar2,__s2), iVar1 == 0)) {
      __s2 = (char *)0x0;
    }
    pcVar2 = (char *)httpd_get_parm(param_1,"tggl_port");
    if (((pcVar2 != (char *)0x0) && (pcVar3 = (char *)nvram_get("tggl_port"), pcVar3 != (char *)0x0)
        ) && (iVar1 = strcmp(pcVar3,pcVar2), iVar1 == 0)) {
      pcVar2 = (char *)0x0;
    }
    pcVar3 = (char *)httpd_get_parm(param_1,"allow_ips");
    if (((pcVar3 != (char *)0x0) && (__s1 = (char *)nvram_get("allow_ips"), __s1 != (char *)0x0)) &&
       (iVar1 = strcmp(__s1,pcVar3), iVar1 == 0)) {
      pcVar3 = (char *)0x0;
    }
    iVar1 = save_variables(param_1,1);
    if (iVar1 != 0) {
      jhl_parm_commit();
      jhl_setwanxx();
      if ((((__s2 == (char *)0x0) && (pcVar2 == (char *)0x0)) ||
          ((start_rzgl(0), __s2 == (char *)0x0 && (pcVar2 == (char *)0x0)))) &&
         (pcVar3 == (char *)0x0)) {
        pcVar2 = "admin-restart";
      }
      else {
        pcVar2 = "jadmin-restart";
      }
      jhl_httpd_reset_user();
      jhl_gl_restart_jhttpd(pcVar2,200);
    }
    if (__s2 == (char *)0x0) {
      local_218 = 0x6572227b;
      local_214 = 0x303a2274;
      local_20c = 0x223a2267;
      local_208 = 0x7d226b6f;
      local_204 = 0;
      local_210 = 0x736d222c;
      httpd_cgi_ret(param_1,&local_218,0x14,4);
      return;
    }
    uVar4 = nvram_get("lan_ipaddr");
    iVar1 = sprintf((char *)&local_218,"{\"ret\":0,\"msg\":\"ok\",\"lan_ipaddr\":\"%s:%s\"}",uVar4,
                    __s2);
  }
  httpd_cgi_ret(param_1,&local_218,iVar1,4);
  return;
}

