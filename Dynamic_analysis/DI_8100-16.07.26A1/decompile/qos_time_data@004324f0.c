/* 
 * Function: qos_time_data 
 * Address: 0x4324f0 
 * Callers: 0x43267c(FUN_0043267c) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a8a4(get_wan_nvarms) 
 */

void qos_time_data(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  char local_40 [2];
  undefined2 uStack_3e;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined *local_14;
  
  local_20 = PTR_s_qos_dk_005d4830;
  local_14 = PTR_s__005d483c;
  local_1c = PTR_s_qos_time_005d4834;
  local_18 = PTR_s_wan_proto_005d4838;
  _local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  puVar1 = (undefined1 *)mem_malloc(0x100000);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 0x7b;
    puVar1[1] = 0;
    iVar2 = get_wan_nvarms(&local_20,puVar1 + 1,0xfffff);
    puVar1[iVar2] = 0x7d;
    (puVar1 + iVar2)[1] = 0;
    httpd_cgi_ret(param_1,puVar1,iVar2 + 1,8);
    return;
  }
  _local_40 = CONCAT22((ushort)uStack_3e._1_1_ << 8,0x7d7b);
  httpd_cgi_ret(param_1,local_40,2,4);
  return;
}

