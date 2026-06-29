/* 
 * Function: httpd_set_xx 
 * Address: 0x4176d4 
 * Callers:  
 * Callees: 0x40c978(httpd_get_cgi), 0x40d7b4(httpd_get_file), 0x416ea0(get_name_hash), 0x416eec(httpd_find_ext_file) 
 */

undefined4 httpd_set_xx(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = get_name_hash();
  iVar2 = httpd_get_file(param_1,uVar1);
  if (iVar2 == 0) {
    iVar2 = httpd_get_cgi(param_1);
    if (iVar2 == 0) {
      iVar2 = httpd_find_ext_file(param_1,uVar1);
      if (iVar2 != 0) {
        *(undefined4 *)(iVar2 + 8) = param_2;
      }
    }
    else {
      *(undefined4 *)(iVar2 + 4) = param_2;
    }
  }
  else {
    *(undefined4 *)(iVar2 + 0xc) = param_2;
  }
  return 0;
}

