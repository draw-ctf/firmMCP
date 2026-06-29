/* 
 * Function: urlgidlist_data 
 * Address: 0x48289c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x433d44(jhl_data_giz) 
 */

void urlgidlist_data(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  undefined4 uVar5;
  char local_78 [12];
  char local_6c [4];
  undefined3 local_68;
  char cStack_65;
  char local_64 [4];
  char local_60;
  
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
      uVar5 = 0x18;
      goto LAB_004829dc;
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
  uVar5 = 0x12;
LAB_004829dc:
  builtin_strncpy(local_78,"{\"err\":\"",8);
  httpd_cgi_ret(param_1,local_78,uVar5,4);
  return;
}

