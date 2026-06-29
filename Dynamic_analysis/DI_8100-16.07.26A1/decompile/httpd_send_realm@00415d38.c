/* 
 * Function: httpd_send_realm 
 * Address: 0x415d38 
 * Callers: 0x41615c(FUN_0041615c) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x413624(httpd_conn_close) 
 */

void httpd_send_realm(int param_1)

{
  char *__src;
  size_t sVar1;
  int iVar2;
  char acStack_210 [512];
  
  __src = (char *)nvram_get("router_name");
  if ((__src == (char *)0x0) || (*__src == '\0')) {
    __src = PTR_DAT_005d43ec;
  }
  sprintf(acStack_210,httpd_errtok,0x191,"");
  strcat(acStack_210,httpd_servertok);
  strcat(acStack_210,httpd_ctclose);
  strcat(acStack_210,PTR_s_WWW_Authenticate__Basic_realm___005d43e8);
  strcat(acStack_210,__src);
  strcat(acStack_210,"\"\r\n\r\n");
  *(undefined1 *)(param_1 + 0x19) = 2;
  *(undefined4 *)(param_1 + 0x19230) = 0;
  sVar1 = strlen(acStack_210);
  iVar2 = httpd_send_data_alloc(param_1,acStack_210,sVar1);
  if ((iVar2 == 0) && (*(int *)(param_1 + 0x1922c) == 0)) {
    httpd_conn_close(param_1);
    return;
  }
  return;
}

