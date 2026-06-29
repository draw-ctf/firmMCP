/* 
 * Function: httpd_file_ext_add 
 * Address: 0x416f74 
 * Callers: 0x482d60(httpd_file_ext_init) 
 * Callees: 0x416ea0(get_name_hash), 0x416eec(httpd_find_ext_file) 
 */

undefined4 httpd_file_ext_add(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  
  iVar1 = get_name_hash(param_1[3]);
  iVar2 = httpd_find_ext_file(param_1[3],iVar1);
  uVar3 = 0xffffffff;
  piVar4 = &gl_vfile_ext_hash + iVar1;
  if (iVar2 == 0) {
    iVar1 = *piVar4;
    uVar3 = 0;
    *param_1 = iVar1;
    if (iVar1 != 0) {
      *(int **)(iVar1 + 4) = param_1;
    }
    param_1[1] = (int)piVar4;
    *piVar4 = (int)param_1;
  }
  return uVar3;
}

