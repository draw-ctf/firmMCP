/* 
 * Function: web_keyword_data 
 * Address: 0x47250c 
 * Callers: 0x472664(web_keyword_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void web_keyword_data(undefined4 param_1)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  char *pcVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  char acStack_19018 [102400];
  
  puVar1 = (undefined2 *)nvram_get("web_keyword_defact");
  if (puVar1 == (undefined2 *)0x0) {
    puVar1 = &DAT_00584bf0;
  }
  puVar2 = (undefined2 *)nvram_get("web_keyword_deflog");
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = &DAT_00584bf0;
  }
  pcVar3 = (char *)nvram_get("web_keyword_block");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "1";
  }
  pcVar4 = (char *)nvram_get("web_keyword_all");
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "";
  }
  uVar5 = snprintf(acStack_19018,0x19000,"{\"def\":\"%s|%s|%s\",\"all\":\"%s\"}",puVar1,puVar2,
                   pcVar3,pcVar4);
  uVar6 = 0x18fff;
  if (uVar5 < 0x19000) {
    uVar6 = uVar5;
  }
  httpd_cgi_ret(param_1,acStack_19018,uVar6,4);
  return;
}

