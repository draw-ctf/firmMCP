/* 
 * Function: dh1024_pem_cgi 
 * Address: 0x4262f0 
 * Callers:  
 * Callees: 0x425cd4(put_file_cgi) 
 */

undefined4 dh1024_pem_cgi(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = put_file_cgi(param_1,"/etc/openvpn/dh1024.pem",0);
  if (iVar1 != 0) {
    return 0;
  }
  nvram_set_txtfile("ovpn_dh1024_pem","/etc/openvpn/dh1024.pem",8000);
  return 0;
}

