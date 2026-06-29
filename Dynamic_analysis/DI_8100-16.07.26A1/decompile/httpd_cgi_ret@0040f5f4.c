/* 
 * Function: httpd_cgi_ret 
 * Address: 0x40f5f4 
 * Callers: 0x410534(httpd_send_auth_pic_file), 0x410780(httpd_send_usb_file), 0x410e48(httpd_dowith_get), 0x41573c(weblogin_asp), 0x415860(weblogin_data), 0x4179dc(exec_service_timeout), 0x4187e0(state_view_data), 0x419354(webgl_data), 0x419514(webgl_asp), 0x419820(huser_data), 0x4198ac(huser_asp), 0x419aa0(FUN_00419aa0), 0x419e70(wan_connect_asp), 0x41a6f4(login_cgi), 0x41b0f4(base_network_data), 0x41e374(base_network1_asp), 0x41e6ec(base_ident_data), 0x41e7e4(base_ident_asp), 0x41eb00(base_time_data), 0x41ec8c(base_ddns_data), 0x41f82c(ddns_asp), 0x41fe9c(base_exec_service_asp), 0x4201f4(tcgl_data), 0x42032c(FUN_0042032c), 0x420410(macset_data), 0x420604(macset_asp), 0x42073c(FUN_0042073c), 0x420874(FUN_00420874), 0x420e0c(router_data), 0x421170(router_asp), 0x42127c(nat_base_data), 0x42145c(nat_base_asp), 0x421594(FUN_00421594), 0x421804(FUN_00421804), 0x421938(dmz_data), 0x421a98(nat_trig_data), 0x421b44(menu_nat_data), 0x4221bc(menu_nat_asp), 0x422ae0(FUN_00422ae0), 0x423664(menu_nat_more_data), 0x4241a4(menu_nat_more_asp), 0x424b04(upnp_data_send), 0x424f18(upnp_ctrl_file_exists), 0x425000(upnp_ctrl_asp), 0x425188(wan_line_detection_timeout), 0x4253f0(wan_line_detection_asp), 0x425620(ovpn_asp), 0x425714(ovpn_data), 0x425868(ovpn_state_data), 0x425b40(FUN_00425b40), 0x425cd4(put_file_cgi), 0x425e9c(org_html), 0x42609c(read_file_asp), 0x4264b0(ovpn_def_asp), 0x4267a8(rd_data), 0x426964(tgfile_htm), 0x426ae4(tgfile_asp), 0x426d20(tgfiles_data), 0x426d7c(tggl_data), 0x426ee4(tggl_asp), 0x42759c(tgfile_cgi), 0x427bbc(mrclfile_cgi), 0x427f48(mrclfile_del_asp), 0x428658(mr_clips_data), 0x4287ac(mrclen_asp), 0x428de8(mrcl_rule_data), 0x42932c(mr_addr_update_data), 0x42987c(port_mode_data), 0x429d34(lan_vlan_data), 0x429ea8(lan_vlan_asp), 0x42a098(auto_reboot_data), 0x42a2c0(jianbin_exception_data), 0x42a6fc(FUN_0042a6fc), 0x42aa88(FUN_0042aa88), 0x42abdc(FUN_0042abdc), 0x42b08c(FUN_0042b08c), 0x42c45c(FUN_0042c45c), 0x42c5c8(upgrade_data), 0x42c88c(FUN_0042c88c), 0x42da50(upfile_cgi), 0x42e280(FUN_0042e280), 0x42e3f8(FUN_0042e3f8), 0x42e5d0(FUN_0042e5d0), 0x42e930(exec_wait_child_timeout), 0x42eb1c(ping_data), 0x42ed4c(ping_asp), 0x42f08c(trace_data), 0x42f2ac(trace_asp), 0x42f61c(wakeup_asp), 0x42f880(qos_data), 0x42fc90(qos_asp), 0x43085c(FUN_0043085c), 0x4314e4(qos_restart_asp), 0x4324f0(qos_time_data), 0x432a10(wansvpns_data), 0x432c30(FUN_00432c30), 0x4330cc(wanll_tu_data), 0x433e80(hilist_data), 0x4342fc(hictlist_data), 0x434814(hictlistxx2_data), 0x434d78(hictlistxx_data), 0x4352e8(shibie_id_data), 0x435704(hictlist_show_data), 0x4358b8(hi_block_asp), 0x435a54(ct_destroy_asp), 0x435d3c(hixx_data), 0x4360cc(qqlist_data), 0x4363e0(spqos_data), 0x436680(spqos_asp), 0x43749c(spqos_txt), 0x437620(spqos_cgi), 0x438b64(yyxz_data), 0x438cd8(FUN_00438cd8), 0x4391b4(yyxz_dlink_asp), 0x439974(ip_group_data), 0x439a18(ip_group_asp), 0x439e04(ctxz_data), 0x439fa8(ctxz_asp), 0x43ac34(FUN_0043ac34), 0x43b274(ddos_data), 0x43b484(ddos_asp), 0x43c508(ip_position_asp), 0x43c584(sq_limit_user_num_data), 0x43c814(FUN_0043c814), 0x43cbb0(FUN_0043cbb0), 0x43ce80(dbsrv_data), 0x43d500(dns_special_debug_data), 0x43da50(shibie_debug_data), 0x43e370(arp_sys_data), 0x43e550(arp_sys_asp), 0x43eea8(arpsts_txt), 0x43efb0(arpstsfile_cgi), 0x43f49c(arp_st_data), 0x43f658(arp_st_asp), 0x43fc08(find_mac_asp), 0x43fe80(arp_list_data), 0x4402f0(arp_list_st_asp), 0x44084c(webcon_data), 0x440a60(saveparm_usb_asp), 0x440f58(restore_usb_cgi), 0x4421c4(wayosparm_cfg), 0x442408(restore_cgi), 0x442850(defaults_asp), 0x44299c(reboot_asp), 0x442a3c(reboot_bar_asp), 0x442bbc(FUN_00442bbc), 0x442e58(FUN_00442e58), 0x4436b0(hi_set_msg_asp), 0x443920(msg_asp), 0x443a48(msg_data), 0x444888(webuser_data), 0x4449d8(FUN_004449d8), 0x444fd0(qj_data), 0x445148(qj_asp), 0x445320(jingx_data), 0x4454f4(jingx_asp), 0x445708(portset_data), 0x445a4c(portset_asp), 0x445bb4(FUN_00445bb4), 0x445cb0(pppoe_base_data), 0x446024(pppoe_base_asp), 0x4467b4(pppoe_list_data), 0x446c48(pppoe_list_opt_asp), 0x446e24(group_data), 0x4471bc(FUN_004471bc), 0x447514(users_txt), 0x4477d0(usersfile_cgi), 0x448230(web_user_data), 0x448694(FUN_00448694), 0x448a1c(web_list_opt_asp), 0x449070(user_data), 0x44923c(user_asp), 0x449de0(user_speed_data), 0x44a60c(rzgl_data), 0x44ad2c(ddate_data), 0x44aec4(FUN_0044aec4), 0x44b000(rzgl_asp), 0x44ba68(webauthfile_cgi), 0x44bc2c(installfile_cgi), 0x44bf5c(flow_warn_data), 0x44c304(flow_warn_file_cgi), 0x44c4c8(user_ddate_data), 0x44c570(ddatefile_cgi), 0x44c8a0(ddate_notifyfile_cgi), 0x44ca64(filegl_asp), 0x44d234(errinfo_htm), 0x44d5d0(errinfo_asp), 0x44d74c(msp_info_htm), 0x44dbfc(notify_asp), 0x44dcd4(webauth_data_send), 0x44e148(auth_data), 0x44e740(auth_asp), 0x44ecf8(tongguang_cgi), 0x44eebc(userinfo_asp), 0x44f308(usernamedown_asp), 0x44f3d4(userinfo_data), 0x44f73c(dhcp_list_data), 0x44fab4(dhcp_detect_list_data_send), 0x4501f0(sq_cgi), 0x450508(FUN_00450508), 0x450718(sq_data), 0x4509e8(sqnum_asp), 0x450a9c(sq_asp), 0x450bfc(FUN_00450bfc), 0x450c94(pppoe_help_data), 0x450d8c(bug_info_data), 0x450df4(thd_group_data), 0x450f50(thd_update_data), 0x451254(thd_group_asp), 0x45160c(thd_member_data), 0x451a08(thdgid_list_data), 0x451be0(thd_member_asp), 0x452120(thd_member_asp2), 0x452918(thd_member_txt), 0x452a20(thd_memberfile_cgi), 0x453028(thdbase_data), 0x45318c(thdbase_asp), 0x45337c(dlink_sys_log_data), 0x4534d8(dlink_sys_log_asp), 0x45356c(sys_log_asp), 0x453ef8(sys_log_data), 0x454598(radius_data), 0x454f4c(usb_all_data), 0x4553f8(usb_umount_asp), 0x455754(usb_paswd_asp), 0x4559e8(wan_3g_data), 0x45621c(usb_3g_status_data), 0x4564c8(usb_3g_connect_asp), 0x456878(FUN_00456878), 0x456c24(FUN_00456c24), 0x456cb0(FUN_00456cb0), 0x456d74(FUN_00456d74), 0x457258(usb_upload_do_rcv), 0x458b20(FUN_00458b20), 0x459ad4(upgrade_filter_auto_data), 0x459c78(upgrade_filter_auto_asp), 0x459ddc(upgrade_filter_timeout), 0x45a0d0(FUN_0045a0d0), 0x45a2bc(FUN_0045a2bc), 0x45a438(FUN_0045a438), 0x45a624(FUN_0045a624), 0x45a864(FUN_0045a864), 0x45a99c(FUN_0045a99c), 0x45aa48(FUN_0045aa48), 0x45aadc(FUN_0045aadc), 0x45ba98(user_list_down_asp), 0x45be1c(switch_port_speed_data), 0x45bec8(switch_port_speed_asp), 0x45c04c(user_sms_data), 0x45c2ac(user_sms_asp), 0x45cac8(FUN_0045cac8), 0x45cd80(dns_tebie_data), 0x45d0cc(dns_acc_data), 0x45d244(dns_url_data), 0x45d390(FUN_0045d390), 0x45da7c(dns_url_asp), 0x45df10(wan_ping_asp), 0x45e05c(wan_ping_data), 0x45e0d8(mail_filter_data), 0x45e328(mail_firewall_data), 0x45e3b4(FUN_0045e3b4), 0x45e77c(mail_white_list_data), 0x45e83c(FUN_0045e83c), 0x45ef0c(upgrade_filter_data), 0x45f20c(upgrade_filter_asp), 0x45f4d4(upgrade_filter_cgi), 0x45f834(dnsc_list_data), 0x45fc0c(FUN_0045fc0c), 0x460184(acc_data), 0x460324(acc_asp), 0x461308(macfilter_data), 0x461538(macfilter_asp), 0x461d40(qos_type_data), 0x461efc(qos_type_asp), 0x4629dc(mrprot_txt), 0x462b10(mrprot_cgi), 0x462f80(mrprot_data), 0x4632d4(mrprot_asp), 0x463d58(mr_data), 0x464530(mr_asp), 0x4654b0(mr_list_data), 0x4655e8(FUN_004655e8), 0x4657e0(homepage_push_data), 0x465938(FUN_00465938), 0x465c40(urlrd_data), 0x465db8(urlrd_asp), 0x466fb4(nthdlist_data), 0x4674c8(thdinfo_list_data), 0x467988(thdname_list_data), 0x467e1c(chk_qq_data), 0x468c54(thdctlist_data), 0x469444(FUN_00469444), 0x4696f8(FUN_004696f8), 0x46a020(wx_mode_data), 0x46a0e0(wx_mode_asp), 0x46a26c(wayos_guanggao_data), 0x46a568(shibie_fbr_check_data), 0x46a860(FUN_0046a860), 0x46a910(FUN_0046a910), 0x46aa40(vpn_data), 0x46ab7c(vpn_asp), 0x46ad50(ipsec_road_data), 0x46b6c8(ipsec_l2tp_data), 0x46b954(ipsec_l2tp_asp), 0x46bd2c(ipsec_net_data), 0x46c054(ipsec_net_asp), 0x46cf88(ipsec_state_data), 0x46d188(ipsec_state_asp), 0x46d4c4(vpn_user_data), 0x46d6f0(vpn_user_asp), 0x46e188(vpn_client_data), 0x46e698(vpn_state_data), 0x46e7b0(vpn_connect_asp), 0x46ea04(public3_js), 0x46eb70(group_template_data), 0x46ecec(user_group_asp), 0x46f320(dns_group_data), 0x46f484(dns_group_asp), 0x46fcb4(dns_member_asp), 0x4704bc(dns_member_txt), 0x4705c4(FUN_004705c4), 0x470744(ips_group_asp), 0x470f5c(shibie_group_data), 0x471190(time_group_data), 0x471298(time_group_asp), 0x4717b4(filter_data), 0x47250c(web_keyword_data), 0x472664(web_keyword_asp), 0x47340c(web_post_data), 0x4734fc(file_exten_data), 0x473628(web_post_asp), 0x473d78(file_exten_asp), 0x47457c(ip_old_list_data), 0x4746f4(shibie_enable_data), 0x4748b0(xwgl_bwr_data), 0x474aac(xwgl_bwr_asp), 0x4752f4(xwgl_get_node_data), 0x475600(xwgl_ref_data), 0x475758(FUN_00475758), 0x47598c(xwgl_ref_asp), 0x47688c(FUN_0047688c), 0x476af4(FUN_00476af4), 0x478774(FUN_00478774), 0x47a8c8(rtwl_security), 0x47c680(FUN_0047c680), 0x47ca14(FUN_0047ca14), 0x47cbd0(FUN_0047cbd0), 0x47d338(wl_wds_apscan_data), 0x47d4fc(FUN_0047d4fc), 0x47d688(FUN_0047d688), 0x480070(url_group_data), 0x4801d0(url_group_asp), 0x4807f0(url_member_data), 0x480a04(url_member_asp), 0x481140(url_member_txt), 0x481248(url_memberfile_cgi), 0x481410(url_rule_data), 0x48161c(FUN_0048161c), 0x481784(url_rule_asp), 0x4826ec(FUN_004826ec), 0x48289c(urlgidlist_data), 0x482a54(url_update_data), 0x482de0(menu_1_1_data), 0x48305c(dlink_index_data), 0x4831d0(login_data), 0x48323c(shut_set_data), 0x4835f8(shut_set_asp), 0x483988(dlink_menu_js) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x40d004(httpd_send_data_not_alloc), 0x40dd80(httpd_send_info), 0x410c48(httpd_send_file), 0x4135d0(mem_free), 0x413624(httpd_conn_close), 0x413e2c(httpd_conn_send_finish) 
 */

undefined4 httpd_cgi_ret(int param_1,char *param_2,size_t param_3,undefined4 param_4)

{
  char cVar1;
  char cVar2;
  char cVar3;
  bool bVar4;
  undefined *__format;
  size_t __n;
  int iVar5;
  int iVar6;
  undefined **ppuVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  char *pcVar14;
  uint uVar15;
  int iVar16;
  code *pcVar17;
  char acStack_1608 [43];
  char acStack_15dd [1357];
  char acStack_1090 [43];
  char acStack_1065 [1357];
  char acStack_b18 [4];
  char acStack_b14 [4];
  char acStack_b10 [4];
  char acStack_b0c [4];
  char acStack_b08 [4];
  char acStack_b04 [4];
  char acStack_b00 [43];
  char acStack_ad5 [1333];
  char acStack_5a0 [43];
  char acStack_575 [1357];
  
  __format = httpd_oktok;
  switch(param_4) {
  default:
    goto switchD_0040f658_caseD_0;
  case 1:
    *(undefined1 *)(param_1 + 0x19) = 2;
    httpd_send_info(param_1,PTR_s_<head><title>Information<_title>_005d10fc,param_2);
    return 0;
  case 2:
    pcVar10 = (char *)(param_1 + 0x220);
    __n = strlen(param_2);
    if (0x18fff < (int)__n) {
      __n = 0x18fff;
    }
    strncpy(pcVar10,param_2,__n);
    *(size_t *)(param_1 + 0x19220) = __n;
    *(undefined1 *)(__n + param_1 + 0x220) = 0;
    *(char **)(param_1 + 0x1c) = pcVar10;
    pcVar10 = strchr(pcVar10,0x3f);
    if (pcVar10 != (char *)0x0) {
      *pcVar10 = '\0';
    }
    *(undefined1 *)(param_1 + 0x19) = 2;
    httpd_send_file(param_1,0);
    return 0;
  case 4:
    if ((*(uint *)(param_1 + 0x10) >> 1 & 1) == 0) {
      uVar15 = *(uint *)(param_1 + 0x14) & 0xfffffffe;
    }
    else {
      uVar15 = *(uint *)(param_1 + 0x14) | 1;
    }
    *(uint *)(param_1 + 0x14) = uVar15;
    iVar6 = sprintf(acStack_1608,__format);
    iVar16 = sprintf(acStack_1608 + iVar6,httpd_servertok);
    iVar5 = sprintf(acStack_1608 + iVar6 + iVar16,httpd_lengthtok,param_3);
    iVar5 = iVar6 + iVar16 + iVar5;
    if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
      ppuVar7 = &httpd_ctclose;
    }
    else {
      ppuVar7 = &httpd_ctalive;
    }
    iVar6 = sprintf(acStack_1608 + iVar5,*ppuVar7);
    uVar15 = *(uint *)(param_1 + 0x14);
    iVar5 = iVar5 + iVar6;
    if ((uVar15 >> 0xc & 1) != 0) {
      iVar6 = sprintf(acStack_1608 + iVar5,"Set-Cookie: %s; path=/\r\n",httpd_set_cookie);
      *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) & 0xffffefff;
      memset(httpd_set_cookie,0,0x100);
      uVar15 = *(uint *)(param_1 + 0x14);
      iVar5 = iVar5 + iVar6;
    }
    pcVar10 = acStack_1608 + iVar5;
    pcVar11 = "Pragma: no-cache\r\nCache-Control: no-cache\r\n";
    do {
      pcVar12 = pcVar11;
      pcVar14 = pcVar10;
      uVar8 = *(undefined4 *)(pcVar12 + 4);
      uVar9 = *(undefined4 *)(pcVar12 + 8);
      *(undefined4 *)pcVar14 = *(undefined4 *)pcVar12;
      *(undefined4 *)(pcVar14 + 4) = uVar8;
      uVar8 = *(undefined4 *)(pcVar12 + 0xc);
      *(undefined4 *)(pcVar14 + 8) = uVar9;
      *(undefined4 *)(pcVar14 + 0xc) = uVar8;
      pcVar10 = pcVar14 + 0x10;
      pcVar11 = pcVar12 + 0x10;
    } while (pcVar12 + 0x10 != " no-cache\r\n");
    uVar8 = *(undefined4 *)(pcVar12 + 0x14);
    uVar9 = *(undefined4 *)(pcVar12 + 0x18);
    pcVar10[0] = ' ';
    pcVar10[1] = 'n';
    pcVar10[2] = 'o';
    pcVar10[3] = '-';
    *(undefined4 *)(pcVar14 + 0x14) = uVar8;
    *(undefined4 *)(pcVar14 + 0x18) = uVar9;
    iVar5 = iVar5 + 0x2b;
    if ((uVar15 >> 0x12 & 1) == 0) {
      if ((uVar15 >> 0xf & 1) == 0) {
        pcVar10 = "Content-Type: text/html;charset=gb2312\r\n\r\n";
        pcVar11 = acStack_1608 + iVar5;
        do {
          pcVar12 = pcVar11;
          pcVar14 = pcVar10;
          uVar8 = *(undefined4 *)(pcVar14 + 4);
          uVar9 = *(undefined4 *)(pcVar14 + 8);
          *(undefined4 *)pcVar12 = *(undefined4 *)pcVar14;
          *(undefined4 *)(pcVar12 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar14 + 0xc);
          *(undefined4 *)(pcVar12 + 8) = uVar9;
          *(undefined4 *)(pcVar12 + 0xc) = uVar8;
          pcVar11 = pcVar12 + 0x10;
          pcVar10 = pcVar14 + 0x10;
        } while (pcVar14 + 0x10 != "gb2312\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar14 + 0x14);
        cVar1 = pcVar14[0x1a];
        cVar2 = pcVar14[0x18];
        cVar3 = pcVar14[0x19];
        pcVar11[0] = 'g';
        pcVar11[1] = 'b';
        pcVar11[2] = '2';
        pcVar11[3] = '3';
        iVar6 = 0x2a;
        *(undefined4 *)(pcVar12 + 0x14) = uVar8;
        pcVar12[0x1a] = cVar1;
        pcVar12[0x18] = cVar2;
        pcVar12[0x19] = cVar3;
      }
      else {
        pcVar10 = acStack_1608 + iVar5;
        pcVar11 = "Content-Type: text/html;charset=utf-8\r\n\r\n";
        do {
          pcVar12 = pcVar11;
          pcVar14 = pcVar10;
          uVar8 = *(undefined4 *)(pcVar12 + 4);
          uVar9 = *(undefined4 *)(pcVar12 + 8);
          *(undefined4 *)pcVar14 = *(undefined4 *)pcVar12;
          *(undefined4 *)(pcVar14 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar12 + 0xc);
          *(undefined4 *)(pcVar14 + 8) = uVar9;
          *(undefined4 *)(pcVar14 + 0xc) = uVar8;
          pcVar10 = pcVar14 + 0x10;
          pcVar11 = pcVar12 + 0x10;
        } while (pcVar12 + 0x10 != "utf-8\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar12 + 0x14);
        cVar1 = pcVar12[0x19];
        cVar2 = pcVar12[0x18];
        pcVar10[0] = 'u';
        pcVar10[1] = 't';
        pcVar10[2] = 'f';
        pcVar10[3] = '-';
        iVar6 = 0x29;
        *(undefined4 *)(pcVar14 + 0x14) = uVar8;
        pcVar14[0x19] = cVar1;
        pcVar14[0x18] = cVar2;
      }
    }
    else {
      pcVar10 = acStack_1608 + iVar5;
      pcVar11 = "Content-Type: application/json;charset=utf-8\r\n\r\n";
      do {
        uVar8 = *(undefined4 *)(pcVar11 + 4);
        uVar9 = *(undefined4 *)(pcVar11 + 8);
        *(undefined4 *)pcVar10 = *(undefined4 *)pcVar11;
        *(undefined4 *)(pcVar10 + 4) = uVar8;
        uVar8 = *(undefined4 *)(pcVar11 + 0xc);
        *(undefined4 *)(pcVar10 + 8) = uVar9;
        pcVar11 = pcVar11 + 0x10;
        *(undefined4 *)(pcVar10 + 0xc) = uVar8;
        pcVar10 = pcVar10 + 0x10;
      } while (pcVar11 != "");
      iVar6 = 0x30;
      *pcVar10 = '\0';
    }
    iVar5 = iVar5 + iVar6;
    bVar4 = (int)(param_3 + iVar5) < 0x578;
    if (bVar4) {
      memcpy(acStack_1608 + iVar5,param_2,param_3);
      iVar5 = param_3 + iVar5;
    }
    iVar5 = httpd_send_data_alloc(param_1,acStack_1608,iVar5);
    if (iVar5 != 0) {
      return 0xffffffff;
    }
    break;
  case 8:
    if ((*(uint *)(param_1 + 0x10) >> 1 & 1) == 0) {
      uVar15 = *(uint *)(param_1 + 0x14) & 0xfffffffe;
    }
    else {
      uVar15 = *(uint *)(param_1 + 0x14) | 1;
    }
    pcVar10 = acStack_1090;
    *(uint *)(param_1 + 0x14) = uVar15;
    iVar5 = sprintf(pcVar10,__format);
    iVar6 = sprintf(pcVar10 + iVar5,httpd_servertok);
    iVar16 = sprintf(pcVar10 + iVar5 + iVar6,httpd_lengthtok,param_3);
    iVar16 = iVar5 + iVar6 + iVar16;
    if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
      ppuVar7 = &httpd_ctclose;
    }
    else {
      ppuVar7 = &httpd_ctalive;
    }
    iVar5 = sprintf(pcVar10 + iVar16,*ppuVar7);
    iVar16 = iVar16 + iVar5;
    pcVar11 = acStack_1090 + iVar16;
    pcVar14 = "Pragma: no-cache\r\nCache-Control: no-cache\r\n";
    do {
      pcVar13 = pcVar14;
      pcVar12 = pcVar11;
      uVar8 = *(undefined4 *)(pcVar13 + 4);
      uVar9 = *(undefined4 *)(pcVar13 + 8);
      *(undefined4 *)pcVar12 = *(undefined4 *)pcVar13;
      *(undefined4 *)(pcVar12 + 4) = uVar8;
      uVar8 = *(undefined4 *)(pcVar13 + 0xc);
      *(undefined4 *)(pcVar12 + 8) = uVar9;
      *(undefined4 *)(pcVar12 + 0xc) = uVar8;
      pcVar11 = pcVar12 + 0x10;
      pcVar14 = pcVar13 + 0x10;
    } while (pcVar13 + 0x10 != " no-cache\r\n");
    uVar8 = *(undefined4 *)(pcVar13 + 0x14);
    uVar9 = *(undefined4 *)(pcVar13 + 0x18);
    pcVar11[0] = ' ';
    pcVar11[1] = 'n';
    pcVar11[2] = 'o';
    pcVar11[3] = '-';
    *(undefined4 *)(pcVar12 + 0x14) = uVar8;
    *(undefined4 *)(pcVar12 + 0x18) = uVar9;
    if ((*(uint *)(param_1 + 0x14) >> 0x12 & 1) == 0) {
      if ((*(uint *)(param_1 + 0x14) >> 0xf & 1) == 0) {
        pcVar11 = "Content-Type: text/html;charset=gb2312\r\n\r\n";
        pcVar14 = acStack_1065 + iVar16;
        do {
          pcVar13 = pcVar14;
          pcVar12 = pcVar11;
          uVar8 = *(undefined4 *)(pcVar12 + 4);
          uVar9 = *(undefined4 *)(pcVar12 + 8);
          *(undefined4 *)pcVar13 = *(undefined4 *)pcVar12;
          *(undefined4 *)(pcVar13 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar12 + 0xc);
          *(undefined4 *)(pcVar13 + 8) = uVar9;
          *(undefined4 *)(pcVar13 + 0xc) = uVar8;
          pcVar14 = pcVar13 + 0x10;
          pcVar11 = pcVar12 + 0x10;
        } while (pcVar12 + 0x10 != "gb2312\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar12 + 0x14);
        cVar1 = pcVar12[0x1a];
        cVar2 = pcVar12[0x18];
        cVar3 = pcVar12[0x19];
        pcVar14[0] = 'g';
        pcVar14[1] = 'b';
        pcVar14[2] = '2';
        pcVar14[3] = '3';
        *(undefined4 *)(pcVar13 + 0x14) = uVar8;
        pcVar13[0x1a] = cVar1;
        pcVar13[0x18] = cVar2;
        pcVar13[0x19] = cVar3;
        iVar5 = 0x2a;
      }
      else {
        pcVar11 = acStack_1065 + iVar16;
        pcVar14 = "Content-Type: text/html;charset=utf-8\r\n\r\n";
        do {
          pcVar13 = pcVar14;
          pcVar12 = pcVar11;
          uVar8 = *(undefined4 *)(pcVar13 + 4);
          uVar9 = *(undefined4 *)(pcVar13 + 8);
          *(undefined4 *)pcVar12 = *(undefined4 *)pcVar13;
          *(undefined4 *)(pcVar12 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar13 + 0xc);
          *(undefined4 *)(pcVar12 + 8) = uVar9;
          *(undefined4 *)(pcVar12 + 0xc) = uVar8;
          pcVar11 = pcVar12 + 0x10;
          pcVar14 = pcVar13 + 0x10;
        } while (pcVar13 + 0x10 != "utf-8\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar13 + 0x14);
        cVar1 = pcVar13[0x19];
        cVar2 = pcVar13[0x18];
        pcVar11[0] = 'u';
        pcVar11[1] = 't';
        pcVar11[2] = 'f';
        pcVar11[3] = '-';
        iVar5 = 0x29;
        *(undefined4 *)(pcVar12 + 0x14) = uVar8;
        pcVar12[0x19] = cVar1;
        pcVar12[0x18] = cVar2;
      }
    }
    else {
      pcVar11 = acStack_1065 + iVar16;
      pcVar14 = "Content-Type: application/json;charset=utf-8\r\n\r\n";
      do {
        uVar8 = *(undefined4 *)(pcVar14 + 4);
        uVar9 = *(undefined4 *)(pcVar14 + 8);
        *(undefined4 *)pcVar11 = *(undefined4 *)pcVar14;
        *(undefined4 *)(pcVar11 + 4) = uVar8;
        uVar8 = *(undefined4 *)(pcVar14 + 0xc);
        *(undefined4 *)(pcVar11 + 8) = uVar9;
        pcVar14 = pcVar14 + 0x10;
        *(undefined4 *)(pcVar11 + 0xc) = uVar8;
        pcVar11 = pcVar11 + 0x10;
      } while (pcVar14 != "");
      iVar5 = 0x30;
      *pcVar11 = '\0';
    }
    iVar5 = iVar16 + 0x2b + iVar5;
    if ((int)(param_3 + iVar5) < 0x578) {
      pcVar11 = acStack_1065 + iVar5 + -0x2b;
      iVar5 = param_3 + iVar5;
      goto LAB_00410254;
    }
LAB_0040fb50:
    bVar4 = true;
    goto LAB_0040fb54;
  case 0x10:
    if ((*(uint *)(param_1 + 0x10) >> 1 & 1) == 0) {
      *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) & 0xfffffffe;
    }
    else {
      *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 1;
    }
    iVar5 = sprintf(acStack_5a0,httpd_oktok);
    iVar6 = sprintf(acStack_5a0 + iVar5,httpd_servertok);
    iVar16 = sprintf(acStack_5a0 + iVar5 + iVar6,httpd_lengthtok,param_3);
    iVar16 = iVar5 + iVar6 + iVar16;
    if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
      ppuVar7 = &httpd_ctclose;
    }
    else {
      ppuVar7 = &httpd_ctalive;
    }
    iVar5 = sprintf(acStack_5a0 + iVar16,*ppuVar7);
    iVar16 = iVar16 + iVar5;
    pcVar10 = acStack_5a0 + iVar16;
    pcVar11 = "Pragma: no-cache\r\nCache-Control: no-cache\r\n";
    do {
      pcVar12 = pcVar11;
      pcVar14 = pcVar10;
      uVar8 = *(undefined4 *)(pcVar12 + 4);
      uVar9 = *(undefined4 *)(pcVar12 + 8);
      *(undefined4 *)pcVar14 = *(undefined4 *)pcVar12;
      *(undefined4 *)(pcVar14 + 4) = uVar8;
      uVar8 = *(undefined4 *)(pcVar12 + 0xc);
      *(undefined4 *)(pcVar14 + 8) = uVar9;
      *(undefined4 *)(pcVar14 + 0xc) = uVar8;
      pcVar10 = pcVar14 + 0x10;
      pcVar11 = pcVar12 + 0x10;
    } while (pcVar12 + 0x10 != " no-cache\r\n");
    uVar8 = *(undefined4 *)(pcVar12 + 0x14);
    uVar9 = *(undefined4 *)(pcVar12 + 0x18);
    pcVar10[0] = ' ';
    pcVar10[1] = 'n';
    pcVar10[2] = 'o';
    pcVar10[3] = '-';
    *(undefined4 *)(pcVar14 + 0x14) = uVar8;
    *(undefined4 *)(pcVar14 + 0x18) = uVar9;
    if ((*(uint *)(param_1 + 0x14) >> 0x12 & 1) == 0) {
      if ((*(uint *)(param_1 + 0x14) >> 0xf & 1) == 0) {
        pcVar10 = "Content-Type: text/html;charset=gb2312\r\n\r\n";
        pcVar11 = acStack_575 + iVar16;
        do {
          pcVar12 = pcVar11;
          pcVar14 = pcVar10;
          uVar8 = *(undefined4 *)(pcVar14 + 4);
          uVar9 = *(undefined4 *)(pcVar14 + 8);
          *(undefined4 *)pcVar12 = *(undefined4 *)pcVar14;
          *(undefined4 *)(pcVar12 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar14 + 0xc);
          *(undefined4 *)(pcVar12 + 8) = uVar9;
          *(undefined4 *)(pcVar12 + 0xc) = uVar8;
          pcVar11 = pcVar12 + 0x10;
          pcVar10 = pcVar14 + 0x10;
        } while (pcVar14 + 0x10 != "gb2312\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar14 + 0x14);
        cVar1 = pcVar14[0x1a];
        cVar2 = pcVar14[0x18];
        cVar3 = pcVar14[0x19];
        pcVar11[0] = 'g';
        pcVar11[1] = 'b';
        pcVar11[2] = '2';
        pcVar11[3] = '3';
        *(undefined4 *)(pcVar12 + 0x14) = uVar8;
        pcVar12[0x1a] = cVar1;
        pcVar12[0x18] = cVar2;
        pcVar12[0x19] = cVar3;
        iVar5 = 0x2a;
      }
      else {
        pcVar10 = acStack_575 + iVar16;
        pcVar11 = "Content-Type: text/html;charset=utf-8\r\n\r\n";
        do {
          pcVar12 = pcVar11;
          pcVar14 = pcVar10;
          uVar8 = *(undefined4 *)(pcVar12 + 4);
          uVar9 = *(undefined4 *)(pcVar12 + 8);
          *(undefined4 *)pcVar14 = *(undefined4 *)pcVar12;
          *(undefined4 *)(pcVar14 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar12 + 0xc);
          *(undefined4 *)(pcVar14 + 8) = uVar9;
          *(undefined4 *)(pcVar14 + 0xc) = uVar8;
          pcVar10 = pcVar14 + 0x10;
          pcVar11 = pcVar12 + 0x10;
        } while (pcVar12 + 0x10 != "utf-8\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar12 + 0x14);
        cVar1 = pcVar12[0x19];
        cVar2 = pcVar12[0x18];
        pcVar10[0] = 'u';
        pcVar10[1] = 't';
        pcVar10[2] = 'f';
        pcVar10[3] = '-';
        iVar5 = 0x29;
        *(undefined4 *)(pcVar14 + 0x14) = uVar8;
        pcVar14[0x19] = cVar1;
        pcVar14[0x18] = cVar2;
      }
    }
    else {
      pcVar10 = acStack_575 + iVar16;
      pcVar11 = "Content-Type: application/json;charset=utf-8\r\n\r\n";
      do {
        uVar8 = *(undefined4 *)(pcVar11 + 4);
        uVar9 = *(undefined4 *)(pcVar11 + 8);
        *(undefined4 *)pcVar10 = *(undefined4 *)pcVar11;
        *(undefined4 *)(pcVar10 + 4) = uVar8;
        uVar8 = *(undefined4 *)(pcVar11 + 0xc);
        *(undefined4 *)(pcVar10 + 8) = uVar9;
        pcVar11 = pcVar11 + 0x10;
        *(undefined4 *)(pcVar10 + 0xc) = uVar8;
        pcVar10 = pcVar10 + 0x10;
      } while (pcVar11 != "");
      iVar5 = 0x30;
      *pcVar10 = '\0';
    }
    iVar5 = iVar16 + 0x2b + iVar5;
    bVar4 = (int)(param_3 + iVar5) < 0x578;
    if (bVar4) {
      memcpy(acStack_575 + iVar5 + -0x2b,param_2,param_3);
      iVar5 = param_3 + iVar5;
    }
    iVar5 = httpd_send_data_alloc(param_1,acStack_5a0,iVar5);
    if (iVar5 != 0) {
      return 0xffffffff;
    }
    break;
  case 0x20:
    if ((*(uint *)(param_1 + 0x10) >> 1 & 1) == 0) {
      uVar15 = *(uint *)(param_1 + 0x14) & 0xfffffffe;
    }
    else {
      uVar15 = *(uint *)(param_1 + 0x14) | 1;
    }
    pcVar10 = acStack_b18;
    *(uint *)(param_1 + 0x14) = uVar15;
    iVar5 = sprintf(pcVar10,__format);
    iVar6 = sprintf(pcVar10 + iVar5,httpd_servertok);
    iVar16 = iVar5 + iVar6 + 0x18;
    builtin_strncpy(acStack_b18 + iVar5 + iVar6,"Cont",4);
    builtin_strncpy(acStack_b14 + iVar5 + iVar6,"ent-",4);
    builtin_strncpy(acStack_b10 + iVar5 + iVar6,"Enco",4);
    builtin_strncpy(acStack_b0c + iVar5 + iVar6,"ding",4);
    builtin_strncpy(acStack_b08 + iVar5 + iVar6,": gz",4);
    builtin_strncpy(acStack_b04 + iVar5 + iVar6,"ip\r\n",4);
    acStack_b00[iVar5 + iVar6] = '\0';
    iVar5 = sprintf(pcVar10 + iVar16,httpd_lengthtok,param_3);
    iVar16 = iVar16 + iVar5;
    if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
      ppuVar7 = &httpd_ctclose;
    }
    else {
      ppuVar7 = &httpd_ctalive;
    }
    iVar5 = sprintf(pcVar10 + iVar16,*ppuVar7);
    iVar16 = iVar16 + iVar5;
    pcVar11 = acStack_b00 + iVar16 + -0x18;
    pcVar14 = "Pragma: no-cache\r\nCache-Control: no-cache\r\n";
    do {
      pcVar13 = pcVar14;
      pcVar12 = pcVar11;
      uVar8 = *(undefined4 *)(pcVar13 + 4);
      uVar9 = *(undefined4 *)(pcVar13 + 8);
      *(undefined4 *)pcVar12 = *(undefined4 *)pcVar13;
      *(undefined4 *)(pcVar12 + 4) = uVar8;
      uVar8 = *(undefined4 *)(pcVar13 + 0xc);
      *(undefined4 *)(pcVar12 + 8) = uVar9;
      *(undefined4 *)(pcVar12 + 0xc) = uVar8;
      pcVar11 = pcVar12 + 0x10;
      pcVar14 = pcVar13 + 0x10;
    } while (pcVar13 + 0x10 != " no-cache\r\n");
    uVar8 = *(undefined4 *)(pcVar13 + 0x14);
    uVar9 = *(undefined4 *)(pcVar13 + 0x18);
    pcVar11[0] = ' ';
    pcVar11[1] = 'n';
    pcVar11[2] = 'o';
    pcVar11[3] = '-';
    *(undefined4 *)(pcVar12 + 0x14) = uVar8;
    *(undefined4 *)(pcVar12 + 0x18) = uVar9;
    if ((*(uint *)(param_1 + 0x14) >> 0x12 & 1) == 0) {
      if ((*(uint *)(param_1 + 0x14) >> 0xf & 1) == 0) {
        pcVar11 = "Content-Type: text/html;charset=gb2312\r\n\r\n";
        pcVar14 = acStack_ad5 + iVar16 + -0x18;
        do {
          pcVar13 = pcVar14;
          pcVar12 = pcVar11;
          uVar8 = *(undefined4 *)(pcVar12 + 4);
          uVar9 = *(undefined4 *)(pcVar12 + 8);
          *(undefined4 *)pcVar13 = *(undefined4 *)pcVar12;
          *(undefined4 *)(pcVar13 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar12 + 0xc);
          *(undefined4 *)(pcVar13 + 8) = uVar9;
          *(undefined4 *)(pcVar13 + 0xc) = uVar8;
          pcVar14 = pcVar13 + 0x10;
          pcVar11 = pcVar12 + 0x10;
        } while (pcVar12 + 0x10 != "gb2312\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar12 + 0x14);
        cVar1 = pcVar12[0x1a];
        cVar2 = pcVar12[0x18];
        cVar3 = pcVar12[0x19];
        pcVar14[0] = 'g';
        pcVar14[1] = 'b';
        pcVar14[2] = '2';
        pcVar14[3] = '3';
        *(undefined4 *)(pcVar13 + 0x14) = uVar8;
        pcVar13[0x1a] = cVar1;
        pcVar13[0x18] = cVar2;
        pcVar13[0x19] = cVar3;
        iVar5 = 0x2a;
      }
      else {
        pcVar11 = acStack_ad5 + iVar16 + -0x18;
        pcVar14 = "Content-Type: text/html;charset=utf-8\r\n\r\n";
        do {
          pcVar13 = pcVar14;
          pcVar12 = pcVar11;
          uVar8 = *(undefined4 *)(pcVar13 + 4);
          uVar9 = *(undefined4 *)(pcVar13 + 8);
          *(undefined4 *)pcVar12 = *(undefined4 *)pcVar13;
          *(undefined4 *)(pcVar12 + 4) = uVar8;
          uVar8 = *(undefined4 *)(pcVar13 + 0xc);
          *(undefined4 *)(pcVar12 + 8) = uVar9;
          *(undefined4 *)(pcVar12 + 0xc) = uVar8;
          pcVar11 = pcVar12 + 0x10;
          pcVar14 = pcVar13 + 0x10;
        } while (pcVar13 + 0x10 != "utf-8\r\n\r\n");
        uVar8 = *(undefined4 *)(pcVar13 + 0x14);
        cVar1 = pcVar13[0x19];
        cVar2 = pcVar13[0x18];
        pcVar11[0] = 'u';
        pcVar11[1] = 't';
        pcVar11[2] = 'f';
        pcVar11[3] = '-';
        iVar5 = 0x29;
        *(undefined4 *)(pcVar12 + 0x14) = uVar8;
        pcVar12[0x19] = cVar1;
        pcVar12[0x18] = cVar2;
      }
    }
    else {
      pcVar11 = acStack_ad5 + iVar16 + -0x18;
      pcVar14 = "Content-Type: application/json;charset=utf-8\r\n\r\n";
      do {
        uVar8 = *(undefined4 *)(pcVar14 + 4);
        uVar9 = *(undefined4 *)(pcVar14 + 8);
        *(undefined4 *)pcVar11 = *(undefined4 *)pcVar14;
        *(undefined4 *)(pcVar11 + 4) = uVar8;
        uVar8 = *(undefined4 *)(pcVar14 + 0xc);
        *(undefined4 *)(pcVar11 + 8) = uVar9;
        pcVar14 = pcVar14 + 0x10;
        *(undefined4 *)(pcVar11 + 0xc) = uVar8;
        pcVar11 = pcVar11 + 0x10;
      } while (pcVar14 != "");
      iVar5 = 0x30;
      *pcVar11 = '\0';
    }
    iVar5 = iVar16 + 0x2b + iVar5;
    if (0x577 < (int)(param_3 + iVar5)) goto LAB_0040fb50;
    pcVar11 = acStack_ad5 + iVar5 + -0x43;
    iVar5 = param_3 + iVar5;
LAB_00410254:
    bVar4 = false;
    memcpy(pcVar11,param_2,param_3);
    mem_free(param_2);
LAB_0040fb54:
    iVar5 = httpd_send_data_alloc(param_1,pcVar10,iVar5);
    if (iVar5 != 0) {
      if (!bVar4) {
        return 0xffffffff;
      }
      mem_free(param_2);
      return 0xffffffff;
    }
    if (!bVar4) goto LAB_0040f98c;
    pcVar17 = httpd_send_data_not_alloc;
    if (*(int *)(param_1 + 0x1922c) != 0) {
      mem_free(param_2);
      httpd_conn_close(param_1);
      return 0xffffffff;
    }
    goto LAB_0040f96c;
  }
  if (!bVar4) {
    pcVar17 = httpd_send_data_alloc;
    if (*(int *)(param_1 + 0x1922c) != 0) {
switchD_0040f658_caseD_0:
      httpd_conn_close(param_1);
      return 0xffffffff;
    }
LAB_0040f96c:
    iVar5 = (*pcVar17)(param_1,param_2,param_3);
    if (iVar5 != 0) {
      return 0xffffffff;
    }
  }
LAB_0040f98c:
  if (*(int *)(param_1 + 0x1922c) == 0) {
    httpd_conn_send_finish(param_1);
  }
  return 0;
}

