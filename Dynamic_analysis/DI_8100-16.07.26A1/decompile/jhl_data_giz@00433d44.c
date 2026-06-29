/* 
 * Function: jhl_data_giz 
 * Address: 0x433d44 
 * Callers: 0x433e80(hilist_data), 0x4342fc(hictlist_data), 0x434814(hictlistxx2_data), 0x434d78(hictlistxx_data), 0x4352e8(shibie_id_data), 0x4360cc(qqlist_data), 0x43f49c(arp_st_data), 0x4467b4(pppoe_list_data), 0x448230(web_user_data), 0x448694(FUN_00448694), 0x449070(user_data), 0x45160c(thd_member_data), 0x451a08(thdgid_list_data), 0x466fb4(nthdlist_data), 0x467988(thdname_list_data), 0x468c54(thdctlist_data), 0x4807f0(url_member_data), 0x4826ec(FUN_004826ec), 0x48289c(urlgidlist_data) 
 * Callees:  
 */

void jhl_data_giz(undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  f_write("/tmp/webdata",param_2,param_3,0,0);
  system("gzip /tmp/webdata");
  iVar1 = f_read("/tmp/webdata.gz",param_2,param_4);
  system("rm -f /tmp/webdata.gz");
  if (0 < iVar1) {
                    /* WARNING: Could not recover jumptable at 0x00433e08. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    httpd_cgi_ret(param_1,param_2,iVar1,0x20);
    return;
  }
  *param_2 = 0x7265227b;
  param_2[1] = 0x223a2272;
  param_2[2] = 0x70697a67;
  param_2[3] = 0x72726520;
  *(undefined1 *)((int)param_2 + 0x11) = 0x7d;
  *(undefined1 *)((int)param_2 + 0x12) = 0;
  *(undefined1 *)(param_2 + 4) = 0x22;
                    /* WARNING: Could not recover jumptable at 0x00433e78. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  httpd_cgi_ret(param_1,param_2,0x12,8);
  return;
}

