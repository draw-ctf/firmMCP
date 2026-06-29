/* 
 * Function: FBR_MD5Final 
 * Address: 0x414fb0 
 * Callers: 0x4150d0(httpd_passwd_md5), 0x415a08(httpd_user_check), 0x415eb0(httpd_send_realm_admin), 0x4162bc(httpd_user_check_cookie), 0x416954(httpd_cgi_user_check), 0x416d14(httpd_cgi_user_check_admin) 
 * Callees: 0x4141d0(FUN_004141d0), 0x414e54(FBR_MD5Update) 
 */

void FBR_MD5Final(uint *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  uint local_50 [14];
  uint local_18;
  uint local_14;
  
  local_18 = *param_1;
  local_14 = param_1[1];
  uVar2 = local_18 >> 3 & 0x3f;
  iVar1 = 0x38;
  if (0x37 < uVar2) {
    iVar1 = 0x78;
  }
  FBR_MD5Update(param_1,&DAT_005d42a0,iVar1 - uVar2);
  iVar3 = 0;
  puVar4 = local_50;
  iVar1 = 0xd;
  do {
    iVar1 = iVar1 + -1;
    *puVar4 = (uint)*(byte *)((int)param_1 + iVar3 + 0x1b) << 0x18 |
              (uint)*(byte *)((int)param_1 + iVar3 + 0x1a) << 0x10 |
              (uint)*(byte *)((int)param_1 + iVar3 + 0x19) << 8 |
              (uint)*(byte *)((int)param_1 + iVar3 + 0x18);
    iVar3 = iVar3 + 4;
    puVar4 = puVar4 + 1;
  } while (-1 < iVar1);
  puVar4 = param_1 + 2;
  FUN_004141d0(puVar4,local_50);
  iVar3 = 0;
  iVar1 = 3;
  do {
    uVar2 = *puVar4;
    iVar1 = iVar1 + -1;
    *(char *)((int)param_1 + iVar3 + 0x5b) = (char)(uVar2 >> 0x18);
    *(char *)((int)param_1 + iVar3 + 0x59) = (char)(uVar2 >> 8);
    *(char *)((int)param_1 + iVar3 + 0x5a) = (char)(uVar2 >> 0x10);
    *(char *)((int)param_1 + iVar3 + 0x58) = (char)uVar2;
    puVar4 = puVar4 + 1;
    iVar3 = iVar3 + 4;
  } while (-1 < iVar1);
  return;
}

