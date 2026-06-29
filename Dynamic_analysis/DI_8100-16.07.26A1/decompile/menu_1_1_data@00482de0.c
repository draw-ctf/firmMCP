/* 
 * Function: menu_1_1_data 
 * Address: 0x482de0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x418128(asp_time), 0x4322b4(get_wans_data), 0x43dfa0(sys_runinfo_get) 
 */

void menu_1_1_data(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  char *__format;
  int iVar3;
  char acStack_19188 [102400];
  undefined1 auStack_188 [50];
  undefined1 auStack_156 [54];
  undefined4 local_120;
  undefined4 local_11c;
  undefined1 auStack_100 [128];
  undefined1 auStack_80 [12];
  undefined4 local_74;
  undefined4 local_64;
  undefined1 auStack_60 [64];
  
  memset(auStack_60,0,0x40);
  get_uptime_sys(auStack_188);
  get_memory(&local_120);
  sq_file_get_id(auStack_100,0x80);
  sys_runinfo_get(auStack_80);
  asp_time(auStack_60);
  iVar1 = sprintf(acStack_19188,
                  "{uptime:\'%s\',atime:\'%s\',ftime:\'%s\',mem_all:\'%u\' ,mem_free:\'%u\',system_time:\'%s\',system_type:\'%s\',system_name:\'%s\',system_version:\'%s%s\',serial_number:\'%s\',host_num:\'%d\',link_num:\'%d\',cpu_7620:\'%d\',wans:"
                  ,auStack_188,auStack_188,auStack_156,local_120,local_11c,auStack_60,&DAT_0057e068,
                  &DAT_0058da40,"DI-8100-",wayos_version,auStack_100,local_64,local_74,1);
  iVar3 = 0;
  iVar2 = get_wans_data(acStack_19188 + iVar1,0x19000 - iVar1);
  builtin_strncpy(acStack_19188 + iVar1 + iVar2,",vpns:[",8);
  iVar1 = iVar1 + iVar2 + 7;
  do {
    __format = ",{iface:%d}";
    iVar2 = iVar3;
    if (iVar3 == 0) {
      __format = "{iface:%d}";
      iVar2 = 0;
    }
    iVar3 = iVar3 + 1;
    iVar2 = sprintf(acStack_19188 + iVar1,__format,iVar2);
    iVar1 = iVar1 + iVar2;
  } while (iVar3 < 0x14);
  acStack_19188[iVar1 + 1] = '\0';
  acStack_19188[iVar1] = ']';
  acStack_19188[iVar1 + 1] = '}';
  acStack_19188[iVar1 + 2] = '\0';
  httpd_cgi_ret(param_1,acStack_19188,iVar1 + 2,4);
  return;
}

