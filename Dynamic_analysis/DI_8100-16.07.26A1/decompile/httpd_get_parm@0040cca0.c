/* 
 * Function: httpd_get_parm 
 * Address: 0x40cca0 
 * Callers: 0x4179dc(exec_service_timeout), 0x419514(webgl_asp), 0x4198ac(huser_asp), 0x419e70(wan_connect_asp), 0x41a6f4(login_cgi), 0x41b0f4(base_network_data), 0x41b77c(jhl_web_save_parms), 0x41b8e4(jhl_web_save_parm), 0x41c430(wan_webset), 0x41e374(base_network1_asp), 0x41e7e4(base_ident_asp), 0x41f82c(ddns_asp), 0x41fe9c(base_exec_service_asp), 0x420874(FUN_00420874), 0x421170(router_asp), 0x4221bc(menu_nat_asp), 0x422ae0(FUN_00422ae0), 0x4241a4(menu_nat_more_asp), 0x425000(upnp_ctrl_asp), 0x425188(wan_line_detection_timeout), 0x4253f0(wan_line_detection_asp), 0x425b40(FUN_00425b40), 0x4267a8(rd_data), 0x426964(tgfile_htm), 0x426ae4(tgfile_asp), 0x426ee4(tggl_asp), 0x427f48(mrclfile_del_asp), 0x4287ac(mrclen_asp), 0x429590(mr_addr_update_asp), 0x429a98(port_mode_asp), 0x429ea8(lan_vlan_asp), 0x42a180(auto_reboot_asp), 0x42a3b4(jianbin_exception_asp), 0x42abdc(FUN_0042abdc), 0x42b08c(FUN_0042b08c), 0x42b95c(save_variables), 0x42c45c(FUN_0042c45c), 0x42da50(upfile_cgi), 0x42e1fc(getinfo), 0x42e3f8(FUN_0042e3f8), 0x42e5d0(FUN_0042e5d0), 0x42eb1c(ping_data), 0x42ed4c(ping_asp), 0x42f08c(trace_data), 0x42f2ac(trace_asp), 0x42f61c(wakeup_asp), 0x42fc90(qos_asp), 0x43085c(FUN_0043085c), 0x4314e4(qos_restart_asp), 0x43267c(FUN_0043267c), 0x4330cc(wanll_tu_data), 0x433e80(hilist_data), 0x4342fc(hictlist_data), 0x434814(hictlistxx2_data), 0x434d78(hictlistxx_data), 0x4352e8(shibie_id_data), 0x435780(FUN_00435780), 0x4358b8(hi_block_asp), 0x435a54(ct_destroy_asp), 0x435d3c(hixx_data), 0x436680(spqos_asp), 0x438b64(yyxz_data), 0x438cd8(FUN_00438cd8), 0x4391b4(yyxz_dlink_asp), 0x439a18(ip_group_asp), 0x439fa8(ctxz_asp), 0x43ac34(FUN_0043ac34), 0x43b484(ddos_asp), 0x43c508(ip_position_asp), 0x43c600(FUN_0043c600), 0x43c814(FUN_0043c814), 0x43cbb0(FUN_0043cbb0), 0x43d0c4(dbsrv_asp), 0x43d58c(FUN_0043d58c), 0x43dadc(FUN_0043dadc), 0x43e550(arp_sys_asp), 0x43f658(arp_st_asp), 0x43fc08(find_mac_asp), 0x4402f0(arp_list_st_asp), 0x440a60(saveparm_usb_asp), 0x440f58(restore_usb_cgi), 0x442850(defaults_asp), 0x442bbc(FUN_00442bbc), 0x442e58(FUN_00442e58), 0x4436b0(hi_set_msg_asp), 0x443920(msg_asp), 0x443a48(msg_data), 0x4449d8(FUN_004449d8), 0x445148(qj_asp), 0x4454f4(jingx_asp), 0x445a4c(portset_asp), 0x446024(pppoe_base_asp), 0x446c48(pppoe_list_opt_asp), 0x4471bc(FUN_004471bc), 0x447514(users_txt), 0x448230(web_user_data), 0x448a1c(web_list_opt_asp), 0x44923c(user_asp), 0x449ea0(FUN_00449ea0), 0x44a60c(rzgl_data), 0x44aec4(FUN_0044aec4), 0x44b000(rzgl_asp), 0x44c4c8(user_ddate_data), 0x44ca64(filegl_asp), 0x44d234(errinfo_htm), 0x44d74c(msp_info_htm), 0x44dbfc(notify_asp), 0x44dcd4(webauth_data_send), 0x44e740(auth_asp), 0x44eebc(userinfo_asp), 0x44f308(usernamedown_asp), 0x44f3d4(userinfo_data), 0x450508(FUN_00450508), 0x4509e8(sqnum_asp), 0x450a9c(sq_asp), 0x4510b8(thd_update_asp), 0x451254(thd_group_asp), 0x451a08(thdgid_list_data), 0x451be0(thd_member_asp), 0x452120(thd_member_asp2), 0x45318c(thdbase_asp), 0x45356c(sys_log_asp), 0x453ef8(sys_log_data), 0x454788(radius_asp), 0x4553f8(usb_umount_asp), 0x455754(usb_paswd_asp), 0x455c78(wan_3g_set), 0x4564c8(usb_3g_connect_asp), 0x456878(FUN_00456878), 0x456cb0(FUN_00456cb0), 0x457258(usb_upload_do_rcv), 0x458b20(FUN_00458b20), 0x459c78(upgrade_filter_auto_asp), 0x45a0d0(FUN_0045a0d0), 0x45a438(FUN_0045a438), 0x45ba98(user_list_down_asp), 0x45bec8(switch_port_speed_asp), 0x45c2ac(user_sms_asp), 0x45d390(FUN_0045d390), 0x45da7c(dns_url_asp), 0x45de08(dns_tebie_asp), 0x45df10(wan_ping_asp), 0x45e1cc(mail_filter_asp), 0x45e3b4(FUN_0045e3b4), 0x45e83c(FUN_0045e83c), 0x45ef0c(upgrade_filter_data), 0x45f20c(upgrade_filter_asp), 0x45f4d4(upgrade_filter_cgi), 0x460324(acc_asp), 0x461538(macfilter_asp), 0x461efc(qos_type_asp), 0x4632d4(mrprot_asp), 0x464530(mr_asp), 0x465938(FUN_00465938), 0x465db8(urlrd_asp), 0x466fb4(nthdlist_data), 0x4674c8(thdinfo_list_data), 0x467988(thdname_list_data), 0x4680c0(chk_qq_asp), 0x468c54(thdctlist_data), 0x4696f8(FUN_004696f8), 0x46a0e0(wx_mode_asp), 0x46a438(wayos_guanggao_asp), 0x46a6d0(FUN_0046a6d0), 0x46b17c(ipsec_road_asp), 0x46b954(ipsec_l2tp_asp), 0x46c054(ipsec_net_asp), 0x46d188(ipsec_state_asp), 0x46d4c4(vpn_user_data), 0x46d6f0(vpn_user_asp), 0x46e300(vpn_client_asp), 0x46e7b0(vpn_connect_asp), 0x46ecec(user_group_asp), 0x46f484(dns_group_asp), 0x46fcb4(dns_member_asp), 0x470744(ips_group_asp), 0x470f5c(shibie_group_data), 0x471298(time_group_asp), 0x4717b4(filter_data), 0x472664(web_keyword_asp), 0x473628(web_post_asp), 0x473d78(file_exten_asp), 0x474680(FUN_00474680), 0x47485c(shibie_enable_asp), 0x4748b0(xwgl_bwr_data), 0x474aac(xwgl_bwr_asp), 0x475758(FUN_00475758), 0x47598c(xwgl_ref_asp), 0x476af4(FUN_00476af4), 0x4779bc(websGetVar), 0x477b58(conf8021x), 0x477d64(confWEP), 0x47817c(confWPA), 0x478774(FUN_00478774), 0x47a9b0(FUN_0047a9b0), 0x47cbd0(FUN_0047cbd0), 0x47d688(FUN_0047d688), 0x4801d0(url_group_asp), 0x480a04(url_member_asp), 0x481784(url_rule_asp), 0x4826ec(FUN_004826ec), 0x48289c(urlgidlist_data), 0x482bbc(url_update_asp), 0x48305c(dlink_index_data), 0x4835f8(shut_set_asp) 
 * Callees: 0x40cb10(__httpd_parm_do) 
 */

char * httpd_get_parm(int param_1,char *param_2)

{
  char cVar1;
  undefined4 *puVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  
  pcVar4 = *(char **)(param_1 + 0x20);
  puVar2 = (undefined4 *)(param_1 + 0x20);
  if (pcVar4 != (char *)0x0) {
    do {
      pcVar3 = param_2;
      if (*pcVar4 == *param_2) {
        do {
          cVar1 = pcVar3[1];
          pcVar3 = pcVar3 + 2;
          pcVar5 = pcVar4 + 1;
          if (pcVar4[1] != cVar1) break;
          cVar1 = *pcVar3;
          pcVar4 = pcVar4 + 2;
          pcVar5 = pcVar4;
        } while (*pcVar4 == cVar1);
      }
      else {
        cVar1 = *param_2;
        pcVar5 = pcVar4;
      }
      if ((cVar1 == '\0') && (*pcVar5 == '=')) {
        __httpd_parm_do(pcVar5 + 1);
        return pcVar5 + 1;
      }
      puVar2 = puVar2 + 1;
      pcVar4 = (char *)*puVar2;
    } while (pcVar4 != (char *)0x0);
  }
  return (char *)0x0;
}

