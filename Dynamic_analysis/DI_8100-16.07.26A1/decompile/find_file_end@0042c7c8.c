/* 
 * Function: find_file_end 
 * Address: 0x42c7c8 
 * Callers: 0x421594(FUN_00421594), 0x425cd4(put_file_cgi), 0x42759c(tgfile_cgi), 0x427bbc(mrclfile_cgi), 0x42da50(upfile_cgi), 0x437620(spqos_cgi), 0x43efb0(arpstsfile_cgi), 0x442408(restore_cgi), 0x4477d0(usersfile_cgi), 0x44ba68(webauthfile_cgi), 0x44bc2c(installfile_cgi), 0x44c304(flow_warn_file_cgi), 0x44c570(ddatefile_cgi), 0x44c8a0(ddate_notifyfile_cgi), 0x44ecf8(tongguang_cgi), 0x4501f0(sq_cgi), 0x452a20(thd_memberfile_cgi), 0x45cac8(FUN_0045cac8), 0x45f4d4(upgrade_filter_cgi), 0x462b10(mrprot_cgi), 0x4655e8(FUN_004655e8), 0x4705c4(FUN_004705c4), 0x481248(url_memberfile_cgi) 
 * Callees:  
 */

int find_file_end(int param_1,void *param_2,int param_3)

{
  int iVar1;
  size_t __n;
  
  if (*(int *)(param_1 + 0x19278) != 0) {
    __n = *(size_t *)(param_1 + 0x1927c);
    while ((int)__n <= param_3) {
      iVar1 = memcmp(param_2,*(void **)(param_1 + 0x19278),__n);
      param_3 = param_3 + -1;
      if (iVar1 == 0) {
        return (int)param_2 + -4;
      }
      param_2 = (void *)((int)param_2 + 1);
    }
  }
  return 0;
}

