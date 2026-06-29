/* 
 * Function: FUN_0045a730 
 * Address: 0x45a730 
 * Callers:  
 * Callees:  
 */

int FUN_0045a730(undefined4 param_1,undefined4 param_2,char *param_3,size_t param_4)

{
  int iVar1;
  
  iVar1 = snprintf(param_3,param_4,
                   "<html><head><script type=\'text/javascript\'>function init(){alert(\'%s\');window.parent.top.unblockUI();window.parent.wys.current_html_open();}</script></head><body onLoad=\'init();\'></body></html>"
                   ,param_2);
  if ((int)param_4 <= iVar1) {
    iVar1 = param_4 - 1;
  }
  return iVar1;
}

