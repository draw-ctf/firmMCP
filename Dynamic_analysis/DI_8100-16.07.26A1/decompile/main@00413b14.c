/* 
 * Function: main 
 * Address: 0x413b14 
 * Callers:  
 * Callees: 0x40c618(httpd_find_type2_init), 0x4122a8(exit_clean), 0x412674(httpd_poll_init), 0x4126f0(httpd_sever_init), 0x4128d0(httpd_tggl_init), 0x412ce4(mem_init_fun), 0x413264(jhl_httpd_reset_user), 0x413864(httpd_poll) 
 */

undefined4 main(int param_1,int param_2)

{
  int iVar1;
  uint __seconds;
  char *__s1;
  sigaction sStack_b0;
  
  if ((1 < param_1) && (iVar1 = strcmp(*(char **)(param_2 + 4),"wait"), iVar1 == 0)) {
    if (param_1 < 3) {
      sleep(0xf);
    }
    else {
      __seconds = J_atoi(*(undefined4 *)(param_2 + 8));
      sleep(__seconds);
    }
  }
  sStack_b0.sa_mask.__val[0] = 1;
  sigaction(0xd,&sStack_b0,(sigaction *)0x0);
  nvram_unset("jhttpd_child_pid");
  signal(2,(__sighandler_t)&LAB_00412334);
  signal(9,(__sighandler_t)&LAB_00412334);
  signal(0xf,(__sighandler_t)&LAB_00412334);
  signal(0xb,(__sighandler_t)&DAT_00412358);
  signal(0x12,(__sighandler_t)0x1);
  signal(0x11,FUN_004132b4);
  signal(0x10,goaSigHandler);
  signal(0x1f,WPSSingleTriggerHandler);
  jhl_httpd_reset_user();
  mem_init_fun();
  httpd_find_type2_init();
  iVar1 = httpd_sever_init(0,gl_httpd_port,10000);
  if (iVar1 == 0) {
    if ((gl_httpd_tggl_port != 0) && (gl_httpd_tggl_port != gl_httpd_port)) {
      httpd_tggl_init(0,gl_httpd_tggl_port,10000);
    }
    iVar1 = httpd_poll_init();
    if (iVar1 == 0) {
      do {
        if ((DAT_005d8454 != 0) || (iVar1 = httpd_poll(0x1e), iVar1 != 0)) break;
        run_timers();
      } while ((((jhl_timer_num != 0) ||
                ((ll_httpd_conn_all_num < 2 ||
                 ((undefined4 **)ll_httpd_conn_used != &ll_httpd_conn_used)))) ||
               ((__s1 = (char *)nvram_get("jhttpd_stop"), __s1 != (char *)0x0 &&
                (iVar1 = strcmp(__s1,"1"), iVar1 == 0)))) ||
              (iVar1 = nvram_get("jhttpd_child_pid"), iVar1 != 0));
    }
  }
  exit_clean(0);
  return 0;
}

