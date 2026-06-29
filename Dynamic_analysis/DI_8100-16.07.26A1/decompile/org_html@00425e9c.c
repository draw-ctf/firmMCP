/* 
 * Function: org_html 
 * Address: 0x425e9c 
 * Callers:  
 * Callees: 0x40d7b4(httpd_get_file), 0x40f5f4(httpd_cgi_ret), 0x411afc(httpd_send_html_file), 0x416ea0(get_name_hash) 
 */

void org_html(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  
  uVar1 = get_name_hash(param_2);
  iVar2 = httpd_get_file(param_2,uVar1);
  if (iVar2 != 0) {
    uVar3 = *(undefined4 *)(**(int **)(iVar2 + 0x20) + 8);
    uVar1 = *(undefined4 *)(**(int **)(iVar2 + 0x20) + 4);
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x4000;
    *(undefined4 *)(param_1 + 0x1c) = param_2;
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
    httpd_send_html_file(param_1,"application/binary-file",uVar1,uVar3);
    return;
  }
  local_d0 = 0x21fbc3;
  local_d8 = 0xd0d3bbc3;
  local_d4 = 0xfebcc4ce;
  httpd_cgi_ret(param_1,&local_d8,0xb,4);
  return;
}

