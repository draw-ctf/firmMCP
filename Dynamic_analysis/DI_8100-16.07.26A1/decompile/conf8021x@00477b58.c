/* 
 * Function: conf8021x 
 * Address: 0x477b58 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void conf8021x(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  
  pcVar1 = (char *)httpd_get_parm(param_2,"RADIUS_Server");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
    pcVar2 = (char *)httpd_get_parm(param_2,"RADIUS_Port");
  }
  else {
    pcVar2 = (char *)httpd_get_parm(param_2,"RADIUS_Port");
  }
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
    pcVar3 = (char *)httpd_get_parm(param_2,"RADIUS_Key");
  }
  else {
    pcVar3 = (char *)httpd_get_parm(param_2,"RADIUS_Key");
  }
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
    pcVar4 = (char *)httpd_get_parm(param_2,"session_timeout_interval");
  }
  else {
    pcVar4 = (char *)httpd_get_parm(param_2,"session_timeout_interval");
  }
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "";
  }
  if (*pcVar4 == '\0') {
    pcVar4 = "0";
  }
  STFs(param_3,"RADIUS_Server",pcVar1);
  STFs(param_3,"RADIUS_Port",pcVar2);
  STFs(param_3,"RADIUS_Key",pcVar3);
  STFs(param_3,"session_timeout_interval",pcVar4);
  updateFlash8021x(param_1);
                    /* WARNING: Could not recover jumptable at 0x00477cd8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  restart8021XDaemon(param_1);
  return;
}

