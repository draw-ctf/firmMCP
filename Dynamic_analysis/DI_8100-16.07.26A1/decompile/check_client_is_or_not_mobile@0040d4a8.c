/* 
 * Function: check_client_is_or_not_mobile 
 * Address: 0x40d4a8 
 * Callers: 0x44e740(auth_asp), 0x44f3d4(userinfo_data) 
 * Callees:  
 */

undefined4 check_client_is_or_not_mobile(int param_1)

{
  undefined4 uVar1;
  char *pcVar2;
  char *pcVar3;
  
  uVar1 = 0;
  if (param_1 != 0) {
    if ((((*(ushort *)(param_1 + 0x12) & 1) == 0) ||
        (pcVar3 = *(char **)(param_1 + 0x19288), pcVar3 == (char *)0x0)) ||
       (((((pcVar2 = strstr(pcVar3,"iPhone"), pcVar2 == (char *)0x0 &&
           (((pcVar2 = strstr(pcVar3,"iPad"), pcVar2 == (char *)0x0 &&
             (pcVar2 = strstr(pcVar3,"iPod"), pcVar2 == (char *)0x0)) &&
            (pcVar2 = strstr(pcVar3,"Android"), pcVar2 == (char *)0x0)))) &&
          (((pcVar2 = strstr(pcVar3,"IEMobile"), pcVar2 == (char *)0x0 &&
            (pcVar2 = strstr(pcVar3,"Symbian"), pcVar2 == (char *)0x0)) &&
           (pcVar2 = strstr(pcVar3,"BlackBerry"), pcVar2 == (char *)0x0)))) &&
         (((pcVar2 = strstr(pcVar3,"Blazer"), pcVar2 == (char *)0x0 &&
           (pcVar2 = strstr(pcVar3,"BOLT"), pcVar2 == (char *)0x0)) &&
          ((pcVar2 = strstr(pcVar3,"Fennec"), pcVar2 == (char *)0x0 &&
           ((((pcVar2 = strstr(pcVar3,"GoBrowser"), pcVar2 == (char *)0x0 &&
              (pcVar2 = strstr(pcVar3,"lris"), pcVar2 == (char *)0x0)) &&
             (pcVar2 = strstr(pcVar3,"Maemo"), pcVar2 == (char *)0x0)) &&
            ((pcVar2 = strstr(pcVar3,"MIB"), pcVar2 == (char *)0x0 &&
             (pcVar2 = strstr(pcVar3,"Minimo"), pcVar2 == (char *)0x0)))))))))) &&
        (((pcVar2 = strstr(pcVar3,"NetFront"), pcVar2 == (char *)0x0 &&
          ((pcVar2 = strstr(pcVar3,"Presto"), pcVar2 == (char *)0x0 &&
           (pcVar2 = strstr(pcVar3,"SEMC"), pcVar2 == (char *)0x0)))) &&
         (((pcVar2 = strstr(pcVar3,"Skyfire"), pcVar2 == (char *)0x0 &&
           (((pcVar2 = strstr(pcVar3,"TeaShark"), pcVar2 == (char *)0x0 &&
             (pcVar2 = strstr(pcVar3,"Teleca"), pcVar2 == (char *)0x0)) &&
            (pcVar2 = strstr(pcVar3,"uZardWeb"), pcVar2 == (char *)0x0)))) &&
          ((pcVar2 = strstr(pcVar3,"Dorothy"), pcVar2 == (char *)0x0 &&
           (pcVar3 = strstr(pcVar3,"Windows Phone"), pcVar3 == (char *)0x0)))))))))) {
      return 0;
    }
    uVar1 = 1;
  }
  return uVar1;
}

