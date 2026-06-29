/* 
 * Function: read_file_buf 
 * Address: 0x425a84 
 * Callers: 0x425b40(FUN_00425b40), 0x42609c(read_file_asp) 
 * Callees: 0x413330(mem_malloc), 0x424a28(do_file) 
 */

undefined4 read_file_buf(char *param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  stat sStack_b0;
  
  uVar2 = 0xffffffff;
  if (param_1 != (char *)0x0) {
    iVar1 = stat(param_1,&sStack_b0);
    uVar2 = 0xfffffffe;
    if (-1 < iVar1) {
      iVar1 = mem_malloc(sStack_b0.st_atim.tv_sec + 0x400);
      uVar2 = 0xfffffffd;
      if (iVar1 != 0) {
        uVar2 = do_file(param_1,iVar1,sStack_b0.st_atim.tv_sec + 0x400);
        *param_2 = iVar1;
      }
    }
  }
  return uVar2;
}

