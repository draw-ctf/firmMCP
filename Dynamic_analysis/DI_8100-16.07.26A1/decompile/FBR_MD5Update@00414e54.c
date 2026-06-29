/* 
 * Function: FBR_MD5Update 
 * Address: 0x414e54 
 * Callers: 0x414fb0(FBR_MD5Final), 0x4150d0(httpd_passwd_md5), 0x415a08(httpd_user_check), 0x415eb0(httpd_send_realm_admin), 0x4162bc(httpd_user_check_cookie), 0x416954(httpd_cgi_user_check), 0x416d14(httpd_cgi_user_check_admin) 
 * Callees: 0x4141d0(FUN_004141d0) 
 */

void FBR_MD5Update(uint *param_1,undefined1 *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint local_60 [16];
  
  uVar2 = *param_1;
  if (uVar2 + param_3 * 8 < uVar2) {
    uVar1 = param_1[1] + 1;
  }
  else {
    uVar1 = param_1[1];
  }
  *param_1 = uVar2 + param_3 * 8;
  iVar6 = param_3 - 1;
  param_1[1] = uVar1 + (param_3 >> 0x1d);
  if (iVar6 != -1) {
    uVar2 = uVar2 >> 3 & 0x3f;
    do {
      while( true ) {
        *(undefined1 *)((int)param_1 + uVar2 + 0x18) = *param_2;
        param_2 = param_2 + 1;
        if (uVar2 + 1 != 0x40) break;
        iVar5 = 0;
        iVar4 = 0xf;
        puVar3 = local_60;
        do {
          iVar4 = iVar4 + -1;
          *puVar3 = (uint)*(byte *)((int)param_1 + iVar5 + 0x1b) << 0x18 |
                    (uint)*(byte *)((int)param_1 + iVar5 + 0x1a) << 0x10 |
                    (uint)*(byte *)((int)param_1 + iVar5 + 0x19) << 8 |
                    (uint)*(byte *)((int)param_1 + iVar5 + 0x18);
          iVar5 = iVar5 + 4;
          puVar3 = puVar3 + 1;
        } while (-1 < iVar4);
        iVar6 = iVar6 + -1;
        FUN_004141d0(param_1 + 2,local_60);
        uVar2 = 0;
        if (iVar6 == -1) {
          return;
        }
      }
      iVar6 = iVar6 + -1;
      uVar2 = uVar2 + 1;
    } while (iVar6 != -1);
  }
  return;
}

