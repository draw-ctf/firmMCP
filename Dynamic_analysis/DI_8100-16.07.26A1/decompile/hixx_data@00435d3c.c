/* 
 * Function: hixx_data 
 * Address: 0x435d3c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void hixx_data(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  char *__s;
  char *pcVar3;
  undefined4 uVar4;
  char local_5a8 [8];
  int local_5a0;
  char local_59c [4];
  uint local_598;
  uint local_594;
  uint local_590;
  undefined4 local_58c;
  undefined4 local_588;
  undefined4 local_584;
  undefined4 local_580;
  undefined4 local_57c;
  undefined4 local_578;
  undefined4 local_574;
  undefined4 local_570;
  undefined4 local_56c;
  undefined4 local_568;
  undefined4 local_564;
  undefined4 local_560;
  undefined4 local_55c;
  undefined4 local_558;
  undefined4 local_554;
  undefined4 local_51c;
  undefined4 local_518;
  undefined4 local_514;
  undefined4 local_510;
  undefined4 local_50c;
  char acStack_1a8 [200];
  char acStack_e0 [200];
  
  iVar1 = httpd_get_parm(param_1,&DAT_00582d90);
  if (iVar1 == 0) {
    local_59c[0] = -0x4e;
    local_59c[1] = -0x45;
    local_59c[2] = -0x4c;
    local_59c[3] = -0x1a;
    local_5a0._0_1_ = -0x2a;
    local_5a0._1_1_ = -9;
    local_5a0._2_1_ = -0x45;
    local_5a0._3_1_ = -6;
    local_598._0_1_ = -0x2c;
    local_598._1_1_ = -0x26;
    local_598._2_1_ = '\"';
    local_598._3_1_ = '}';
    local_594 = local_594 & 0xffffff00;
    uVar4 = 0x14;
  }
  else {
    uVar2 = J_atoi(iVar1);
    __s = (char *)mem_malloc(0x800);
    if (__s != (char *)0x0) {
      memset(local_5a8,0,0x400);
      local_598 = uVar2 >> 0x18 | uVar2 >> 8 & 0xff00 | (uVar2 & 0xff00) << 8 | uVar2 << 0x18;
      local_5a8[0] = '\r';
      local_5a8[1] = '\0';
      local_5a8[2] = '\0';
      local_5a8[3] = '\0';
      local_59c[0] = '\x04';
      local_59c[1] = '\0';
      local_59c[2] = '\0';
      local_59c[3] = '\0';
      local_5a8[4] = 'T';
      local_5a8[5] = '\x01';
      local_5a8[6] = '\0';
      local_5a8[7] = '\0';
      iVar1 = jianhl_order_opt_fun(local_5a8,0x154);
      if (iVar1 == 0) {
        if (local_5a0 == 0) {
          sprintf(acStack_1a8,"all:%u ; TCP:%u;UDP:%u;ICMP:%u;OTHER:%u",local_588,local_584,
                  local_580,local_57c,local_578);
          sprintf(acStack_e0,"all:%u ; TCP:%u;UDP:%u;ICMP:%u;OTHER:%u",local_51c,local_518,local_514
                  ,local_510,local_50c);
          iVar1 = sprintf(__s,
                          "{\"ctm\":%u,\"ct\":%u,\"zct\":%u,\"ct_max\":\"%s\",\"ddos\":\"%s\",\"zup\":%u,\"zupk\":%u,\"zdw\":%u,\"zdwk\":%u,\"up\":%u,\"qup\":%u,\"dw\":%u,\"qdw\":%u}"
                          ,local_590,local_58c,local_574,acStack_1a8,acStack_e0,local_570,local_568,
                          local_56c,local_564,local_560,local_55c,local_558,local_554);
        }
        else {
          if (local_5a0 - 1U < 0x38) {
            pcVar3 = *(char **)(jhlret_err_str + local_5a0 * 4);
            if (pcVar3 == (char *)0x0) {
              pcVar3 = "not find err!";
            }
          }
          else {
            pcVar3 = "not find err!";
          }
          iVar1 = sprintf(__s,"{\"err\":\"%s\"}",pcVar3);
        }
      }
      else {
        iVar1 = 0x17;
        builtin_strncpy(__s,"{\"err\":\"get_opt false\"}",0x18);
      }
      httpd_cgi_ret(param_1,__s,iVar1,8);
      return;
    }
    local_59c[0] = 'm';
    local_59c[1] = 'a';
    local_59c[2] = 'l';
    local_59c[3] = 'l';
    local_5a0._0_1_ = 'm';
    local_5a0._1_1_ = 'e';
    local_5a0._2_1_ = 'm';
    local_5a0._3_1_ = '_';
    local_598._0_1_ = 'o';
    local_598._1_1_ = 'c';
    local_598._2_1_ = ' ';
    local_598._3_1_ = 'e';
    local_594._0_1_ = 'r';
    local_594._1_1_ = 'r';
    local_594._2_1_ = '\"';
    local_594._3_1_ = '}';
    uVar4 = 0x18;
    local_590 = local_590 & 0xffffff00;
  }
  builtin_strncpy(local_5a8,"{\"err\":\"",8);
  httpd_cgi_ret(param_1,local_5a8,uVar4,4);
  return;
}

