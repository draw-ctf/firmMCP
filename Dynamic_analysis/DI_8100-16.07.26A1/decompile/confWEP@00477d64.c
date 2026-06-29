/* 
 * Function: confWEP 
 * Address: 0x477d64 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void confWEP(undefined4 param_1,int param_2)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  undefined4 uVar10;
  int iVar11;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"DefaultKeyID");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
    pcVar2 = (char *)httpd_get_parm(param_1,"Key1Str");
  }
  else {
    pcVar2 = (char *)httpd_get_parm(param_1,"Key1Str");
  }
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
    pcVar3 = (char *)httpd_get_parm(param_1,"Key2Str");
  }
  else {
    pcVar3 = (char *)httpd_get_parm(param_1,"Key2Str");
  }
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
    pcVar4 = (char *)httpd_get_parm(param_1,"Key3Str");
  }
  else {
    pcVar4 = (char *)httpd_get_parm(param_1,"Key3Str");
  }
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "";
    pcVar5 = (char *)httpd_get_parm(param_1,"Key4Str");
  }
  else {
    pcVar5 = (char *)httpd_get_parm(param_1,"Key4Str");
  }
  if (pcVar5 == (char *)0x0) {
    pcVar5 = "";
    pcVar6 = (char *)httpd_get_parm(param_1,"Key1Type");
  }
  else {
    pcVar6 = (char *)httpd_get_parm(param_1,"Key1Type");
  }
  if (pcVar6 == (char *)0x0) {
    pcVar6 = "";
    pcVar7 = (char *)httpd_get_parm(param_1,"Key2Type");
  }
  else {
    pcVar7 = (char *)httpd_get_parm(param_1,"Key2Type");
  }
  if (pcVar7 == (char *)0x0) {
    pcVar7 = "";
    pcVar8 = (char *)httpd_get_parm(param_1,"Key3Type");
  }
  else {
    pcVar8 = (char *)httpd_get_parm(param_1,"Key3Type");
  }
  if (pcVar8 == (char *)0x0) {
    pcVar8 = "";
    pcVar9 = (char *)httpd_get_parm(param_1,"Key4Type");
  }
  else {
    pcVar9 = (char *)httpd_get_parm(param_1,"Key4Type");
  }
  if (pcVar9 == (char *)0x0) {
    pcVar9 = "";
  }
  STFs(param_2,"DefaultKeyID",pcVar1);
  STFs(param_2,"Key1Type",pcVar6);
  STFs(param_2,"Key2Type",pcVar7);
  STFs(param_2,"Key3Type",pcVar8);
  iVar11 = param_2 + 1;
  STFs(param_2,"Key4Type",pcVar9);
  uVar10 = racat("Key1Str",iVar11);
  nvram_set(uVar10,pcVar2);
  uVar10 = racat("Key2Str",iVar11);
  nvram_set(uVar10,pcVar3);
  uVar10 = racat("Key3Str",iVar11);
  nvram_set(uVar10,pcVar4);
  uVar10 = racat("Key4Str",iVar11);
                    /* WARNING: Could not recover jumptable at 0x00478024. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  nvram_set(uVar10,pcVar5);
  return;
}

