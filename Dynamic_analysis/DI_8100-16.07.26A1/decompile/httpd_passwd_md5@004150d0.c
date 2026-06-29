/* 
 * Function: httpd_passwd_md5 
 * Address: 0x4150d0 
 * Callers: 0x412d6c(set_jhttpd_info) 
 * Callees: 0x414e18(FBR_MD5Init), 0x414e54(FBR_MD5Update), 0x414fb0(FBR_MD5Final) 
 */

void httpd_passwd_md5(char *param_1,undefined4 param_2)

{
  int iVar1;
  char acStack_180 [256];
  undefined1 auStack_80 [88];
  byte local_28;
  byte local_27;
  byte local_26;
  byte local_25;
  byte local_24;
  byte local_23;
  byte local_22;
  byte local_21;
  byte local_20;
  byte local_1f;
  byte local_1e;
  byte local_1d;
  byte local_1c;
  byte local_1b;
  byte local_1a;
  byte local_19;
  
  memset(acStack_180,0,0x100);
  iVar1 = snprintf(acStack_180,0x100,"%s%s%sjhttpd",&DAT_0057e060,param_2,&DAT_0057e068);
  FBR_MD5Init(auStack_80);
  FBR_MD5Update(auStack_80,acStack_180,iVar1);
  FBR_MD5Final(auStack_80);
  sprintf(param_1,"%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",(uint)local_28,
          (uint)local_27,(uint)local_26,(uint)local_25,(uint)local_24,(uint)local_23,(uint)local_22,
          (uint)local_21,(uint)local_20,(uint)local_1f,(uint)local_1e,(uint)local_1d,(uint)local_1c,
          (uint)local_1b,(uint)local_1a,(uint)local_19);
  return;
}

