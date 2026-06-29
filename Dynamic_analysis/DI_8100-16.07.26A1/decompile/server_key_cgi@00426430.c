/* 
 * Function: server_key_cgi 
 * Address: 0x426430 
 * Callers:  
 * Callees: 0x425cd4(put_file_cgi) 
 */

undefined4 server_key_cgi(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = put_file_cgi(param_1,"/etc/openvpn/server.key",0);
  if (iVar1 != 0) {
    return 0;
  }
  nvram_set_txtfile("ovpn_server_key","/etc/openvpn/server.key",8000);
  return 0;
}

