/* 
 * Function: mrcl_rule_data 
 * Address: 0x428de8 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x428940(get_mrcl_type_data), 0x4322b4(get_wans_data) 
 */

void mrcl_rule_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char acStack_19018 [102400];
  
  pcVar1 = (char *)nvram_get("mrcl_rule");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  iVar2 = sprintf(acStack_19018,"{all:\'%s\',wans:",pcVar1);
  iVar3 = get_wans_data(acStack_19018 + iVar2,0x19000 - iVar2);
  iVar4 = sprintf(acStack_19018 + iVar2 + iVar3,",type:%s",pcVar1);
  iVar4 = iVar2 + iVar3 + iVar4;
  iVar2 = get_mrcl_type_data(acStack_19018 + iVar4,0x19000 - iVar4);
  iVar4 = iVar4 + iVar2;
  acStack_19018[iVar4] = '}';
  acStack_19018[iVar4 + 1] = '\0';
  httpd_cgi_ret(param_1,acStack_19018,iVar4 + 1,4);
  return;
}

