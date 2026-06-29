/* 
 * Function: FUN_004826ec 
 * Address: 0x4826ec 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x433d44(jhl_data_giz) 
 */

void FUN_004826ec(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  char local_78 [8];
  char local_70 [4];
  char local_6c [4];
  uint local_68;
  char local_64 [2];
  char local_62;
  
  iVar1 = httpd_get_parm(param_1,&DAT_00589404);
  if (iVar1 != 0) {
    uVar2 = J_atoi(iVar1);
    if (uVar2 - 1 < 0xff) {
      puVar3 = (undefined4 *)mem_malloc(0x100000);
      if (puVar3 != (undefined4 *)0x0) {
        *puVar3 = 0x20205b;
        iVar1 = url_gid_member_get((int)puVar3 + 3,0xffffd,uVar2 & 0xff);
        puVar4 = (undefined1 *)((int)puVar3 + iVar1 + 2);
        puVar4[1] = 0;
        *puVar4 = 0x5d;
        jhl_data_giz(param_1,puVar3,iVar1 + 3,0x100000);
        return;
      }
      local_78[4] = ':';
      local_78[5] = '\'';
      local_78[6] = 'm';
      local_78[7] = 'e';
      local_62 = '\0';
      local_70[0] = 'm';
      local_70[1] = '_';
      local_70[2] = 'm';
      local_70[3] = 'a';
      local_6c[0] = 'l';
      local_6c[1] = 'l';
      local_6c[2] = 'o';
      local_6c[3] = 'c';
      local_68._0_1_ = ' ';
      local_68._1_1_ = 'e';
      local_68._2_1_ = 'r';
      local_68._3_1_ = 'r';
      local_64[0] = '\'';
      local_64[1] = '}';
      uVar5 = 0x16;
      goto LAB_00482824;
    }
  }
  local_78[4] = ':';
  local_78[5] = '\'';
  local_78[6] = -0x29;
  local_78[7] = -0x17;
  local_70[0] = -0x4e;
  local_70[1] = -0x45;
  local_70[2] = -0x4c;
  local_70[3] = -0x1a;
  local_6c[0] = -0x2c;
  local_6c[1] = -0x26;
  local_6c[2] = '\'';
  local_6c[3] = '}';
  local_68 = local_68 & 0xffffff00;
  uVar5 = 0x10;
LAB_00482824:
  builtin_strncpy(local_78,"{err",4);
  httpd_cgi_ret(param_1,local_78,uVar5,4);
  return;
}

