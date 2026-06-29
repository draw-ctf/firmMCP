/* 
 * Function: upnp_data_send 
 * Address: 0x424b04 
 * Callers: 0x424e4c(upnp_data) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms), 0x424a28(do_file), 0x4322b4(get_wans_data) 
 */

void upnp_data_send(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined1 *puVar4;
  int iVar5;
  char local_80 [4];
  char local_7c [4];
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68 [56];
  undefined *local_30;
  undefined *local_2c;
  undefined *local_28;
  undefined *local_24;
  undefined *local_20;
  
  local_30 = PTR_s_upnp_enable_005d4528;
  local_20 = PTR_s__005d4538;
  local_2c = PTR_s_upnp_mnp_005d452c;
  local_28 = PTR_s_upnp_waniface_005d4530;
  local_24 = PTR_s__005d4534;
  puVar1 = (undefined1 *)mem_malloc(0x19000);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 0x7b;
    puVar1[1] = 0;
    iVar2 = get_nvarms(&local_30,puVar1 + 1,0x18fff);
    iVar5 = iVar2 + 8;
    *(undefined4 *)(puVar1 + iVar2 + 1) = 0x6e617722;
    *(undefined4 *)((int)(puVar1 + iVar2 + 1) + 4) = 0x3a2273;
    iVar2 = get_wans_data(puVar1 + iVar5,0x19000 - iVar5);
    puVar3 = (undefined4 *)(puVar1 + iVar5 + iVar2);
    *puVar3 = 0x7075222c;
    puVar3[1] = 0x645f706e;
    iVar5 = iVar5 + iVar2 + 0xe;
    puVar3[2] = 0x22617461;
    *(undefined1 *)(puVar3 + 3) = 0x3a;
    *(undefined1 *)((int)puVar3 + 0xd) = 0x5b;
    *(undefined1 *)((int)puVar3 + 0xe) = 0;
    iVar2 = do_file("/var/spool/upnp.js",puVar1 + iVar5,0x19000 - iVar5);
    unlink("/var/spool/upnp.js");
    puVar4 = puVar1 + iVar5 + iVar2;
    *puVar4 = 0x5d;
    puVar4[2] = 0;
    puVar4[1] = 0x7d;
    httpd_cgi_ret(param_1,puVar1,iVar5 + iVar2 + 2,8);
    return;
  }
  local_80[0] = '{';
  local_80[1] = '\"';
  local_80[2] = 'm';
  local_80[3] = 's';
  local_7c[0] = 'g';
  local_7c[1] = '\"';
  local_7c[2] = ':';
  local_7c[3] = '\"';
  local_74[0] = 'm';
  local_74[1] = 'a';
  local_74[2] = 'l';
  local_74[3] = 'l';
  local_68[0] = '!';
  local_68[1] = '\"';
  local_68[2] = '}';
  local_68[3] = '\0';
  local_78[0] = 'm';
  local_78[1] = 'e';
  local_78[2] = 'm';
  local_78[3] = '_';
  local_70[0] = 'o';
  local_70[1] = 'c';
  local_70[2] = ' ';
  local_70[3] = 'f';
  local_6c[0] = 'a';
  local_6c[1] = 'l';
  local_6c[2] = 's';
  local_6c[3] = 'e';
  httpd_cgi_ret(param_1,local_80,0x1b,4);
  return;
}

