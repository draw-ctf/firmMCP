/* 
 * Function: confWPA 
 * Address: 0x47817c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void confWPA(undefined4 param_1,undefined4 param_2)

{
  char *pcVar1;
  char *pcVar2;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"EncrypType");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
    pcVar2 = (char *)httpd_get_parm(param_1,"RekeyInterval");
  }
  else {
    pcVar2 = (char *)httpd_get_parm();
  }
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  STFs(param_2,"EncrypType",pcVar1);
  STFs(param_2,"DefaultKeyID",&DAT_00584384);
  STFs(param_2,"RekeyInterval",pcVar2);
  STFs(param_2,"RekeyMethod","RekeyMethod");
                    /* WARNING: Could not recover jumptable at 0x00478290. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  STFs(param_2,"IEEE8021X",&DAT_00584bf0);
  return;
}

