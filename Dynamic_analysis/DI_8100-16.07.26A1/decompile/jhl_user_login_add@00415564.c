/* 
 * Function: jhl_user_login_add 
 * Address: 0x415564 
 * Callers: 0x415a08(httpd_user_check), 0x4162bc(httpd_user_check_cookie) 
 * Callees: 0x40e7c4(get_sys_time), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x41523c(jhl_user_login_init), 0x415434(jhl_user_login_save) 
 */

undefined4 jhl_user_login_add(undefined *param_1,undefined *param_2)

{
  bool bVar1;
  undefined *puVar2;
  uint uVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined **ppuVar6;
  undefined **ppuVar7;
  int *piVar8;
  
  uVar3 = get_sys_time();
  if (0x4db659db < uVar3) {
    ppuVar7 = (undefined **)user_login_list;
    if (user_login_init == 0) {
      jhl_user_login_init();
      ppuVar6 = (undefined **)user_login_list;
      if ((undefined **)user_login_list != &user_login_list) goto LAB_004155e0;
LAB_00415650:
      puVar2 = PTR_user_login_list_005d43e4;
      bVar1 = 99 < user_login_num;
      if (bVar1) {
        iVar5 = *(int *)PTR_user_login_list_005d43e4;
        piVar8 = *(int **)(PTR_user_login_list_005d43e4 + 4);
        user_login_num = user_login_num + -1;
        *piVar8 = iVar5;
        *(undefined4 *)puVar2 = 0x100100;
        *(int **)(iVar5 + 4) = piVar8;
        *(undefined1 **)(puVar2 + 4) = &DAT_00200200;
        mem_free(puVar2);
      }
      puVar4 = (undefined4 *)mem_malloc(0x14);
      if (puVar4 == (undefined4 *)0x0) {
        if (!bVar1) {
          return 0;
        }
        jhl_user_login_save();
      }
      else {
        user_login_num = user_login_num + 1;
        puVar4[2] = param_1;
        puVar4[3] = uVar3;
        puVar4[4] = param_2;
        *puVar4 = user_login_list;
        *(undefined4 **)(user_login_list + 4) = puVar4;
        user_login_list = (undefined *)puVar4;
        puVar4[1] = &user_login_list;
        jhl_user_login_save();
      }
      return 0;
    }
    do {
      ppuVar6 = ppuVar7;
      if (ppuVar7 == &user_login_list) goto LAB_00415650;
LAB_004155e0:
      ppuVar7 = (undefined **)*ppuVar6;
      if (0xe10 < uVar3 - (int)ppuVar6[3]) goto LAB_00415650;
    } while ((ppuVar6[2] != param_1) || (ppuVar6[4] != param_2));
  }
  return 0;
}

