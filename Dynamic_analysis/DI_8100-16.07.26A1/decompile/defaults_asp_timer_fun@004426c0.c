/* 
 * Function: defaults_asp_timer_fun 
 * Address: 0x4426c0 
 * Callers: 0x442bbc(FUN_00442bbc) 
 * Callees: 0x42bfd0(prepare_upgrade) 
 */

void defaults_asp_timer_fun(int param_1)

{
  undefined *local_28;
  undefined *local_24;
  undefined *local_20;
  undefined4 local_1c;
  undefined *local_18;
  undefined *local_14;
  undefined *local_10;
  undefined4 local_c;
  
  prepare_upgrade();
  killall("pppoecd",0xf);
  sleep(1);
  if (param_1 != 1) {
    local_c = DAT_005d48fc;
    local_10 = PTR_s_nvram_005d48f8;
    local_18 = PTR_s_mtd_erase_005d48f0;
    local_14 = PTR_DAT_005d48f4;
    _eval(&local_18,0,0,0);
    sleep(3);
    set_action(8);
    system("echo \"config 1 System will reboot!\" >/dev/console");
                    /* WARNING: Subroutine does not return */
    reboot(0x1234567);
  }
  local_1c = DAT_005d48ec;
  local_28 = PTR_s_nvram_005d48e0;
  local_24 = PTR_s_defaults_005d48e4;
  local_20 = PTR_s___yes_005d48e8;
  _eval(&local_28,0,0,0);
  sleep(3);
  set_action(8);
  system("echo \"config 1 System will reboot!\" >/dev/console");
                    /* WARNING: Subroutine does not return */
  reboot(0x1234567);
}

