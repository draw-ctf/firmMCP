/* 
 * Function: get_name_hash 
 * Address: 0x416ea0 
 * Callers: 0x40c618(httpd_find_type2_init), 0x40c6dc(httpd_find_type2), 0x40dc98(httpd_file_init), 0x410c48(httpd_send_file), 0x4110e4(httpd_do_recv), 0x416f74(httpd_file_ext_add), 0x4176d4(httpd_set_xx), 0x425e9c(org_html) 
 * Callees:  
 */

uint get_name_hash(byte *param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  bVar1 = *param_1;
  while (bVar1 != 0) {
    uVar2 = uVar2 * 0x10 + (uint)bVar1;
    uVar3 = uVar2 & 0xf0000000;
    param_1 = param_1 + 1;
    if (uVar3 != 0) {
      uVar2 = (uVar2 ^ uVar3 >> 0x18) & ~uVar3;
    }
    bVar1 = *param_1;
  }
  return uVar2 & 0xfff;
}

