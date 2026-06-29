/* 
 * Function: web_post_data 
 * Address: 0x47340c 
 * Callers: 0x473628(web_post_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void web_post_data(undefined4 param_1)

{
  undefined *puVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  char acStack_19010 [102400];
  
  puVar1 = (undefined *)nvram_get("web_post_defact");
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &DAT_00584384;
  }
  pcVar2 = (char *)nvram_get("web_post_all2");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  uVar3 = snprintf(acStack_19010,0x19000,"{\"def\":\"%s\",\"all\":\"%s\"}",puVar1,pcVar2);
  uVar4 = 0x18fff;
  if (uVar3 < 0x19000) {
    uVar4 = uVar3;
  }
  httpd_cgi_ret(param_1,acStack_19010,uVar4,4);
  return;
}

