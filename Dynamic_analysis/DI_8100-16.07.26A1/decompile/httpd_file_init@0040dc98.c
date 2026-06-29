/* 
 * Function: httpd_file_init 
 * Address: 0x40dc98 
 * Callers: 0x412ce4(mem_init_fun) 
 * Callees: 0x416ea0(get_name_hash) 
 */

undefined4 httpd_file_init(void)

{
  undefined4 *puVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  undefined **ppuVar6;
  
  puVar1 = &gl_vfile_ext_hash;
  iVar4 = 0xfff;
  do {
    iVar4 = iVar4 + -1;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  } while (-1 < iVar4);
  puVar1 = &gl_file_hash;
  iVar4 = 0xfff;
  do {
    iVar4 = iVar4 + -1;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  } while (-1 < iVar4);
  puVar1 = &gl_cgi_ext_hash;
  iVar4 = 0xfff;
  do {
    iVar4 = iVar4 + -1;
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  } while (-1 < iVar4);
  iVar4 = 0x120;
  ppuVar6 = &httpd_all_file;
  do {
    piVar5 = (int *)*ppuVar6;
    iVar4 = iVar4 + -1;
    ppuVar6 = ppuVar6 + 1;
    iVar2 = get_name_hash(piVar5[2]);
    piVar3 = &gl_file_hash + iVar2;
    iVar2 = *piVar3;
    *piVar5 = iVar2;
    if (iVar2 != 0) {
      *(int **)(iVar2 + 4) = piVar5;
    }
    piVar5[1] = (int)piVar3;
    *piVar3 = (int)piVar5;
  } while (iVar4 != 0);
  return 0;
}

