/* 
 * Function: thdgid_list_data 
 * Address: 0x451a08 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x433d44(jhl_data_giz), 0x4517f0(thd_member_get_by_gid) 
 */

void thdgid_list_data(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  char local_78 [12];
  char local_6c [4];
  undefined3 local_68;
  char cStack_65;
  char local_64 [4];
  char local_60;
  
  iVar1 = httpd_get_parm(param_1,&DAT_00589404);
  if (iVar1 != 0) {
    iVar1 = J_atoi(iVar1);
    if (iVar1 - 1U < 0xff) {
      puVar2 = (undefined4 *)mem_malloc(0x100000);
      if (puVar2 != (undefined4 *)0x0) {
        *puVar2 = 0x6c61227b;
        puVar2[1] = 0x223a226c;
        *(undefined1 *)(puVar2 + 2) = 0;
        iVar1 = thd_member_get_by_gid(puVar2 + 2,0xffff8,iVar1);
        puVar3 = (undefined1 *)((int)puVar2 + iVar1 + 8);
        puVar3[2] = 0;
        *puVar3 = 0x22;
        puVar3[1] = 0x7d;
        jhl_data_giz(param_1,puVar2,iVar1 + 10,0x100000);
        return;
      }
      local_60 = '\0';
      local_78[8] = 'm';
      local_78[9] = 'e';
      local_78[10] = 'm';
      local_78[0xb] = '_';
      local_6c[0] = 'm';
      local_6c[1] = 'a';
      local_6c[2] = 'l';
      local_6c[3] = 'l';
      local_68._0_1_ = 'o';
      local_68._1_1_ = 'c';
      local_68._2_1_ = ' ';
      cStack_65 = 'e';
      local_64[0] = 'r';
      local_64[1] = 'r';
      local_64[2] = '\"';
      local_64[3] = '}';
      uVar4 = 0x18;
      goto LAB_00451b68;
    }
  }
  local_78[8] = -0x29;
  local_78[9] = -0x17;
  local_78[10] = -0x4e;
  local_78[0xb] = -0x45;
  local_6c[0] = -0x4c;
  local_6c[1] = -0x1a;
  local_6c[2] = -0x2c;
  local_6c[3] = -0x26;
  local_68 = 0x7d22;
  uVar4 = 0x12;
LAB_00451b68:
  builtin_strncpy(local_78,"{\"err\":\"",8);
  httpd_cgi_ret(param_1,local_78,uVar4,4);
  return;
}

