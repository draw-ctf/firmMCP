/* 
 * Function: server_crt_cgi 
 * Address: 0x426390 
 * Callers:  
 * Callees: 0x425cd4(put_file_cgi) 
 */

undefined4 server_crt_cgi(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = put_file_cgi(param_1,"/etc/openvpn/server.crt",0);
  if (iVar1 != 0) {
    return 0;
  }
  nvram_set_txtfile("ovpn_server_crt","/etc/openvpn/server.crt",8000);
  return 0;
}

