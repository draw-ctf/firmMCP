/* 
 * Function: sys_log_asp 
 * Address: 0x45356c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void sys_log_asp(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  int iVar5;
  code *pcVar6;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined1 local_70;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"id");
  if (pcVar1 != (char *)0x0) {
    ppuVar4 = &ll_log_str;
    iVar5 = 0;
    puVar3 = ll_log_str;
    while (puVar3 != (undefined *)0x0) {
      iVar5 = iVar5 + 1;
      iVar2 = strcmp(*ppuVar4,pcVar1);
      if (iVar2 == 0) {
        pcVar1 = ppuVar4[1];
        if (pcVar1 != (char *)0x0) {
          if (pcVar1 == (char *)0xffffffff) {
            log_del_file_all("/var/log/messages");
            pcVar6 = log_del_file_all;
            pcVar1 = "/var/log/messages2";
          }
          else if (pcVar1 == (char *)0xfffffffe) {
            log_del_file_all("/var/log/openvpn.log");
            pcVar6 = log_del_file_all;
            pcVar1 = "/var/log/openvpn2.log";
          }
          else if (pcVar1 == (char *)0x1) {
            del_log_data(1);
            pcVar1 = (char *)0x1b;
            pcVar6 = del_log_data;
          }
          else {
            pcVar6 = del_log_data;
            if (pcVar1 == (char *)0x1c) {
              pcVar6 = log_del_file_all;
              pcVar1 = "/etc/racoon/ipsec.log";
            }
          }
          (*pcVar6)(pcVar1);
          local_80 = CONCAT13(local_80._3_1_,0x5d5b);
          httpd_cgi_ret(param_1,&local_80,2,4);
          return;
        }
        break;
      }
      ppuVar4 = &ll_log_str + iVar5 * 2;
      puVar3 = (&ll_log_str)[iVar5 * 2];
    }
  }
  local_80 = 0x7265227b;
  local_7c = 0x223a2272;
  local_74 = 0x7d227272;
  local_70 = 0;
  local_78 = 0x65206469;
  httpd_cgi_ret(param_1,&local_80,0x10,4);
  return;
}

