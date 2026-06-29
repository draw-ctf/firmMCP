/* 
 * Function: FUN_00475758 
 * Address: 0x475758 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void FUN_00475758(undefined4 param_1)

{
  byte bVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined4 local_438;
  undefined4 local_434;
  undefined4 local_430;
  undefined4 local_42c;
  undefined2 local_428;
  undefined1 local_426;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  bVar1 = 0;
  pcVar2 = (char *)httpd_get_parm(param_1,"name");
  local_434._0_1_ = bVar1;
  local_438._3_1_ = (byte)local_434;
  if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
    iVar7 = 0x12;
    local_438 = 0x7265227b;
    local_426 = 0;
    local_434 = 0x223a2272;
    local_430 = 0xc6b3fbc3;
    local_42c = 0xedb4f6b3;
    local_428 = 0x7d22;
  }
  else {
    iVar3 = mem_malloc(0x80000);
    if (iVar3 == 0) {
      iVar7 = 2;
      local_438 = CONCAT13(local_438._3_1_,0x7d7b);
    }
    else {
      local_438 = CONCAT22((ushort)local_438._3_1_ << 8,0x207b);
      jhl_parm_get("xwgl_all",iVar3,0x80000);
      iVar4 = nvparm_get_str(iVar3,0x3c,10,pcVar2,0x7c,0,&local_38);
      iVar7 = 2;
      if (iVar4 != 0) {
        uVar5 = snprintf((char *)((int)&local_438 + 2),0x3fe,
                         "\"name\":\"%s\",\"en\":\"%s\",\"user_id\":\"%s\",\"shibie_id\":\"%s\",\"timeVal\":\"%s\",\"act\":\"%s\",\"log\":\"%s\",\"rpri\":\"%s\""
                         ,local_38,local_34,local_30,local_2c,local_28,local_24,local_20,local_1c);
        uVar6 = 0x3fd;
        if (uVar5 < 0x3fe) {
          uVar6 = uVar5;
        }
        iVar7 = uVar6 + 2;
      }
      *(undefined1 *)((int)&local_438 + iVar7 + 1) = 0;
      *(undefined1 *)((int)&local_438 + iVar7) = 0x7d;
      mem_free(iVar3);
      iVar7 = iVar7 + 1;
    }
  }
  httpd_cgi_ret(param_1,&local_438,iVar7,4);
  return;
}

