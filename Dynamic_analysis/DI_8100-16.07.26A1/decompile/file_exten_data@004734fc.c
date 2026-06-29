/* 
 * Function: file_exten_data 
 * Address: 0x4734fc 
 * Callers: 0x473d78(file_exten_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void file_exten_data(undefined4 param_1)

{
  undefined *puVar1;
  char *pcVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  char acStack_19018 [102400];
  
  puVar1 = (undefined *)nvram_get("file_exten_defact");
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &DAT_00584384;
  }
  pcVar2 = (char *)nvram_get("file_exten_block");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "1";
  }
  pcVar3 = (char *)nvram_get("file_exten_all2");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  uVar4 = snprintf(acStack_19018,0x19000,
                   "{\"app\":\"%s\",\"def\":\"%s\",\"block\":\"%s\",\"all\":\"%s\"}",
                   "exe,bat,rar,zip,arj,txt,doc,docx,dot,xls,xlsx,ppt,pptx,wps,rtf,pdf,wav,mp3,ram,rm,avi,mpg,swf,fla,gz"
                   ,puVar1,pcVar2,pcVar3);
  uVar5 = 0x18fff;
  if (uVar4 < 0x19000) {
    uVar5 = uVar4;
  }
  httpd_cgi_ret(param_1,acStack_19018,uVar5,4);
  return;
}

