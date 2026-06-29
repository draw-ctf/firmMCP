/* 
 * Function: httpd_send_realm_admin 
 * Address: 0x415eb0 
 * Callers: 0x41615c(FUN_0041615c) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x413624(httpd_conn_close), 0x414e18(FBR_MD5Init), 0x414e54(FBR_MD5Update), 0x414fb0(FBR_MD5Final) 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void httpd_send_realm_admin(int param_1)

{
  time_t tVar1;
  size_t sVar2;
  int iVar3;
  char acStack_680 [1024];
  char acStack_280 [512];
  undefined1 auStack_80 [88];
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  
  tVar1 = time((time_t *)0x0);
  if (jhl_realm_init == 0) {
    jhl_realm_init = 1;
    _jhl_realm_str = tVar1;
    _DAT_005f7cf4 = tVar1;
    _DAT_005f7cf8 = tVar1;
    _DAT_005f7cfc = tVar1;
  }
  FBR_MD5Init(auStack_80);
  FBR_MD5Update(auStack_80,&jhl_realm_str,0x10);
  FBR_MD5Final(auStack_80);
  _jhl_realm_str = local_28;
  _DAT_005f7cf4 = local_24;
  _DAT_005f7cf8 = local_20;
  _DAT_005f7cfc = local_1c;
  sprintf(acStack_280,"%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",
          local_28 & 0xff,local_28 >> 8 & 0xff,local_28 >> 0x10 & 0xff,local_28 >> 0x18,
          local_24 & 0xff,local_24 >> 8 & 0xff,local_24 >> 0x10 & 0xff,local_24 >> 0x18,
          local_20 & 0xff,local_20 >> 8 & 0xff,local_20 >> 0x10 & 0xff,local_20 >> 0x18,
          local_1c & 0xff,local_1c >> 8 & 0xff,local_1c >> 0x10 & 0xff,local_1c >> 0x18);
  sprintf(acStack_680,httpd_errtok,0x191,"");
  strcat(acStack_680,httpd_servertok);
  strcat(acStack_680,httpd_ctclose);
  strcat(acStack_680,PTR_s_WWW_Authenticate__Basic_realm___005d43e8);
  strcat(acStack_680,acStack_280);
  strcat(acStack_680,"\"\r\n\r\n");
  *(undefined1 *)(param_1 + 0x19) = 2;
  *(undefined4 *)(param_1 + 0x19230) = 0;
  sVar2 = strlen(acStack_680);
  iVar3 = httpd_send_data_alloc(param_1,acStack_680,sVar2);
  if ((iVar3 == 0) && (*(int *)(param_1 + 0x1922c) == 0)) {
    httpd_conn_close(param_1);
    return;
  }
  return;
}

