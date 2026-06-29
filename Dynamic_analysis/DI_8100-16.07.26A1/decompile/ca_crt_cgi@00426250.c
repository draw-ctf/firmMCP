/* 
 * Function: ca_crt_cgi 
 * Address: 0x426250 
 * Callers:  
 * Callees: 0x425cd4(put_file_cgi) 
 */

undefined4 ca_crt_cgi(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = put_file_cgi(param_1,"/etc/openvpn/ca.crt",0);
  if (iVar1 != 0) {
    return 0;
  }
  nvram_set_txtfile("ovpn_ca_crt","/etc/openvpn/ca.crt",8000);
  return 0;
}

