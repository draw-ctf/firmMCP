/* 
 * Function: find_file_head 
 * Address: 0x42c770 
 * Callers: 0x421594(FUN_00421594), 0x425cd4(put_file_cgi), 0x42759c(tgfile_cgi), 0x427bbc(mrclfile_cgi), 0x42da50(upfile_cgi), 0x437620(spqos_cgi), 0x43efb0(arpstsfile_cgi), 0x442408(restore_cgi), 0x4477d0(usersfile_cgi), 0x44ba68(webauthfile_cgi), 0x44bc2c(installfile_cgi), 0x44c304(flow_warn_file_cgi), 0x44c570(ddatefile_cgi), 0x44c8a0(ddate_notifyfile_cgi), 0x44ecf8(tongguang_cgi), 0x4501f0(sq_cgi), 0x452a20(thd_memberfile_cgi), 0x45cac8(FUN_0045cac8), 0x45f4d4(upgrade_filter_cgi), 0x462b10(mrprot_cgi), 0x4655e8(FUN_004655e8), 0x4705c4(FUN_004705c4), 0x481248(url_memberfile_cgi) 
 * Callees:  
 */

char * find_file_head(undefined4 param_1,char *param_2)

{
  char *pcVar1;
  char *pcVar2;
  
  pcVar2 = (char *)0x0;
  if (param_2 != (char *)0x0) {
    pcVar1 = strstr(param_2,"\r\n\r\n");
    pcVar2 = pcVar1 + 4;
    if (pcVar1 == (char *)0x0) {
      pcVar2 = (char *)0x0;
    }
  }
  return pcVar2;
}

