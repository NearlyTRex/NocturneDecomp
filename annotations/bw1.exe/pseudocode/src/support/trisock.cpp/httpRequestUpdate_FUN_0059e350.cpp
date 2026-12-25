// Name: support_trisock.cpp_httpRequestUpdate_FUN_0059e350
// Address: 0059e350
// Address Range: [[0059e350, 0059ed1d]]
// Convention: __cdecl
// Signature: int __cdecl support_trisock_cpp_httpRequestUpdate_FUN_0059e350(void *request,char *status_text)

#include "nocturne.h"

int __cdecl support_trisock_cpp_httpRequestUpdate_FUN_0059e350(void *request,char *status_text)

{
  CSocket *this_ptr;
  char cVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  uint *puVar10;
  char *pcVar11;
  byte bVar12;
  char acStack_a00 [1024];
  char acStack_600 [648];
  uint auStack_378 [12];
  char acStack_348 [256];
  char acStack_248 [256];
  char acStack_148 [256];
  char acStack_48 [32];
  int iStack_28;
  int iStack_24;
  char *pcStack_20;
  char *pcStack_1c;
  int iStack_18;
  char *pcStack_14;
  
  bVar12 = 0;
  switch(*(int *)((int)request + 0xd28)) {
  case 1:
    __arrinit(auStack_378,0xc,&g_IpAddrTypeInfo);
    iVar5 = support_trisock_cpp_dnsRequestGetResult_FUN_0059de30
                      ((void *)((int)request + 0xd30),acStack_600);
    pcVar9 = (char *)((int)request + 0x400);
    if (iVar5 == 2) {
      if (acStack_600[0] != '\0') {
        pcVar11 = acStack_600;
        do {
          cVar1 = *pcVar11;
          *pcVar9 = cVar1;
          if (cVar1 == '\0') break;
          cVar1 = pcVar11[1];
          pcVar11 = pcVar11 + 2;
          pcVar9[1] = cVar1;
          pcVar9 = pcVar9 + 2;
        } while (cVar1 != '\0');
      }
      this_ptr = (CSocket *)((int)request + 0xd2c);
      *(uint *)((int)request + 0xd28) = 2;
      *(uint *)((int)request + 0x600) = auStack_378[0];
      support_trisock_cpp_CSocket_closeSocket_FUN_0059cc40(this_ptr);
      support_trisock_cpp_CSocket_createSocket_FUN_0059c910(this_ptr);
      support_trisock_cpp_CSocket_setSocketBlocking_FUN_0059cd70(this_ptr,0);
      support_trisock_cpp_CSocket_bindSocket_FUN_0059c980(this_ptr,0);
      iVar5 = support_trisock_cpp_CSocket_connectSocket_FUN_0059c9d0
                        (this_ptr,(SNetworkAddr *)((int)request + 0x600));
      if (iVar5 == 0) {
        *(uint *)((int)request + 0xd28) = 0xfffffffd;
        _sprintf((char *)((int)request + 0xa18),"Error connecting socket to %s",
                   (int)request + 0x400);
      }
    }
    else if (iVar5 != 1) {
      _sprintf((char *)((int)request + 0xa18),"DNS error resolving %s",pcVar9);
      *(uint *)((int)request + 0xd28) = 0xfffffffe;
    }
    break;
  case 2:
    uVar7 = 4;
    iVar5 = support_trisock_cpp_CSocket_isSocketValid_FUN_0059c970
                      ((CSocket *)((int)request + 0xd2c));
    if (iVar5 != 0) {
      uVar7 = support_trisock_cpp_CSocket_pollSocketStatus_FUN_0059ca30
                        ((CSocket *)((int)request + 0xd2c));
    }
    if ((uVar7 & 4) == 0) {
      if ((uVar7 & 2) != 0) {
        *(uint *)((int)request + 0xd18) = 0;
        piVar2 = *(int **)((int)request + 0xd20);
        *(uint *)((int)request + 0xd28) = 3;
        if ((piVar2 != (int *)0x0) && (iVar5 = (**(code **)(*piVar2 + 0x18))(piVar2), -1 < iVar5)) {
          (**(code **)(**(int **)((int)request + 0xd20) + 0x14))
                    (*(int **)((int)request + 0xd20),0,2);
          uVar3 = (**(code **)(**(int **)((int)request + 0xd20) + 0x18))
                            (*(int **)((int)request + 0xd20));
          *(uint *)((int)request + 0xd18) = uVar3;
          (**(code **)(**(int **)((int)request + 0xd20) + 0x14))
                    (*(int **)((int)request + 0xd20),iVar5,0);
          if (*(int *)((int)request + 0xd18) < 0) {
            *(uint *)((int)request + 0xd18) = 0;
          }
          else {
            *(int *)((int)request + 0xd18) = *(int *)((int)request + 0xd18) - iVar5;
          }
        }
        puVar10 = &DAT_00625aa0;
        pcVar9 = acStack_248;
        for (iVar5 = 0x40; iVar5 != 0; iVar5 = iVar5 + -1) {
          *(uint *)pcVar9 = *puVar10;
          puVar10 = puVar10 + (uint)bVar12 * -2 + 1;
          pcVar9 = pcVar9 + ((uint)bVar12 * -2 + 1) * 4;
        }
        engine_dosio_cpp_splitPath_FUN_00479580
                  ((char *)((int)request + 0x500),(char *)0x0,(char *)0x0,(char *)0x0,acStack_348);
        iVar5 = _stricmp(acStack_348,".cgi");
        if ((iVar5 == 0) ||
           (iVar5 = _stricmp(acStack_348,".asp"), iVar5 == 0)) {
          pcVar11 = "Cache-Control: no-cache\r\n";
          pcVar9 = acStack_248;
          do {
            cVar1 = *pcVar11;
            *pcVar9 = cVar1;
            if (cVar1 == '\0') break;
            cVar1 = pcVar11[1];
            pcVar11 = pcVar11 + 2;
            pcVar9[1] = cVar1;
            pcVar9 = pcVar9 + 2;
          } while (cVar1 != '\0');
        }
        if (*(int *)((int)request + 0xd18) < 1) {
          _sprintf(acStack_a00,"GET %s HTTP/1.0\r\nHost: %s:%d\r\n%sConnection: close\r\n\r\n",(int)request + 0x500,
                     (int)request + 0x400,(uint)*(ushort *)((int)request + 0x604),acStack_248);
        }
        else {
          _sprintf(acStack_a00,"POST %s HTTP/1.0\r\nHost: %s:%d\r\n%sContent-length: %d\r\n\r\n",(int)request + 0x500,
                     (int)request + 0x400,(uint)*(ushort *)((int)request + 0x604),acStack_248,
                     *(int *)((int)request + 0xd18));
        }
        uVar7 = 0xffffffff;
        pcVar9 = acStack_a00;
        do {
          if (uVar7 == 0) break;
          uVar7 = uVar7 - 1;
          cVar1 = *pcVar9;
          pcVar9 = pcVar9 + (uint)bVar12 * -2 + 1;
        } while (cVar1 != '\0');
        iVar5 = support_trisock_cpp_CSocket_sendSocketData_FUN_0059cbc0
                          ((CSocket *)((int)request + 0xd2c),acStack_a00,~uVar7 - 1,
                           (SNetworkAddr *)0x0);
        if (iVar5 == 0) {
          *(uint *)((int)request + 0xd28) = 0xfffffffc;
          _sprintf((char *)((int)request + 0xa18),"Error requesting %s",
                     (int)request + 0x500);
        }
      }
    }
    else {
      *(uint *)((int)request + 0xd28) = 0xfffffffd;
      _sprintf((char *)((int)request + 0xa18),"Error contacting %s",(int)request + 0x400);
    }
    break;
  case 3:
    uVar7 = 4;
    iVar5 = support_trisock_cpp_CSocket_isSocketValid_FUN_0059c970
                      ((CSocket *)((int)request + 0xd2c));
    if (iVar5 != 0) {
      uVar7 = support_trisock_cpp_CSocket_pollSocketStatus_FUN_0059ca30
                        ((CSocket *)((int)request + 0xd2c));
    }
    if ((uVar7 & 4) == 0) {
      iVar5 = *(int *)((int)request + 0xd18);
      if (iVar5 < 1) {
        *(byte *)((int)request + 0x810) = 0;
        *(uint *)((int)request + 0xd1c) = 0;
        *(uint *)((int)request + 0xd28) = 4;
      }
      else if ((uVar7 & 2) != 0) {
        iVar4 = 0x200;
        if (iVar5 < 0x200) {
          iVar4 = iVar5;
        }
        iVar5 = (**(code **)(**(int **)((int)request + 0xd20) + 0x10))
                          (*(int **)((int)request + 0xd20),(char *)((int)request + 0x610),iVar4);
        if (iVar5 == iVar4) {
          iVar8 = support_trisock_cpp_CSocket_sendSocketData_FUN_0059cbc0
                            ((CSocket *)((int)request + 0xd2c),(char *)((int)request + 0x610),iVar4,
                             (SNetworkAddr *)0x0);
          if (iVar8 == 0) {
            iVar5 = -1;
          }
          else {
            *(int *)((int)request + 0xd18) = *(int *)((int)request + 0xd18) - iVar4;
          }
        }
        if (iVar5 != iVar4) {
          *(uint *)((int)request + 0xd28) = 0xfffffffc;
          _sprintf((char *)((int)request + 0xa18),"Error requesting %s",
                     (int)request + 0x400);
        }
      }
    }
    else {
      *(uint *)((int)request + 0xd28) = 0xfffffffc;
      _sprintf((char *)((int)request + 0xa18),"Error requesting %s",(int)request + 0x400);
    }
    break;
  case 4:
    if (*(int *)((int)request + 0xd28) == 4) {
      pcStack_20 = (char *)((int)request + 0xa18);
      iStack_24 = (int)request + 0x60c;
      pcStack_1c = (char *)((int)request + 0x81f);
      pcStack_14 = (char *)((int)request + 0x810);
LAB_0059e87b:
      do {
        if (1 < *(int *)((int)request + 0xd1c)) {
          iVar5 = wincore_winrun_cpp_getTime_FUN_005b2420();
          iStack_18 = (int)request + 0x610;
          iVar4 = 0;
          goto LAB_0059eab8;
        }
        uVar7 = 0xffffffff;
        pcVar9 = pcStack_14;
        do {
          if (uVar7 == 0) break;
          uVar7 = uVar7 - 1;
          cVar1 = *pcVar9;
          pcVar9 = pcVar9 + (uint)bVar12 * -2 + 1;
        } while (cVar1 != '\0');
        uVar7 = ~uVar7 - 1;
        iVar5 = uVar7 + (int)request;
        while( true ) {
          do {
            *(byte *)(iVar5 + 0x810) = 0;
            iVar4 = support_trisock_cpp_httpRequestGetByte_FUN_0059ee60(request,0);
            if (iVar4 < 0) goto switchD_0059e373_default;
          } while (iVar4 == 0xd);
          if (iVar4 == 10) break;
          if (uVar7 < 0x1ff) {
            uVar7 = uVar7 + 1;
            *(char *)(iVar5 + 0x810) = (char)iVar4;
            iVar5 = iVar5 + 1;
          }
        }
        if ((int)uVar7 < 0) break;
        if (*(int *)((int)request + 0xd1c) == 0) {
          pcVar11 = "Unknown error";
          pcVar9 = acStack_148;
          iStack_28 = -1;
          do {
            cVar1 = *pcVar11;
            *pcVar9 = cVar1;
            if (cVar1 == '\0') break;
            cVar1 = pcVar11[1];
            pcVar11 = pcVar11 + 2;
            pcVar9[1] = cVar1;
            pcVar9 = pcVar9 + 2;
          } while (cVar1 != '\0');
          sscanf(pcStack_14,"%*[^ ]%d %255[^\n]",&iStack_28,acStack_148);
          if (iStack_28 == -1) {
            _sprintf(pcStack_20,"Invalid HTTP header returned by server");
            *(uint *)((int)request + 0xd28) = 0xfffffffb;
            break;
          }
          if (399 < iStack_28) {
            _sprintf(pcStack_20,"%d: %s",iStack_28,acStack_148);
            *(uint *)((int)request + 0xd28) = 0xfffffffb;
            break;
          }
          if (299 < iStack_28) {
            _sprintf(pcStack_20,"Not implemented: %d: %s",iStack_28,acStack_148);
            *(uint *)((int)request + 0xd28) = 0xfffffffb;
            break;
          }
          *(uint *)((int)request + 0x60c) = 0xffffffff;
          *(byte *)((int)request + 0x810) = 0;
          *(uint *)((int)request + 0xd1c) = 1;
LAB_0059e970:
          iVar5 = *(int *)((int)request + 0xd28);
        }
        else {
          if (*(int *)((int)request + 0xd1c) != 1) goto LAB_0059e970;
          if (*(char *)((int)request + 0x810) == '\0') {
            *(uint *)((int)request + 0xd1c) = 2;
            *(uint *)((int)request + 0x608) = 0;
            if (*(int *)((int)request + 0xd28) != 4) break;
            goto LAB_0059e87b;
          }
          iVar5 = _strnicmp(pcStack_14,"Content-length:",0xf);
          if (iVar5 == 0) {
            sscanf(pcStack_1c,"%d",iStack_24);
          }
          *(byte *)((int)request + 0x810) = 0;
          iVar5 = *(int *)((int)request + 0xd28);
        }
      } while (iVar5 == 4);
    }
  }
switchD_0059e373_default:
  switch(*(uint *)((int)request + 0xd28)) {
  case 0:
    *status_text = '\0';
    return *(int *)((int)request + 0xd28);
  case 1:
    _sprintf(status_text,"Looking up %s...",(int)request + 0x400);
    return *(int *)((int)request + 0xd28);
  case 2:
    support_trisock_cpp_formatSocketAddress_FUN_0059c830
              ((SNetworkAddr *)((int)request + 0x600),acStack_48);
    _sprintf(status_text,"Contacting %s...",acStack_48);
    return *(int *)((int)request + 0xd28);
  case 3:
    _sprintf(status_text,"Requesting %s...",(int)request + 0x500);
    return *(int *)((int)request + 0xd28);
  case 4:
    iVar5 = -1;
    if (0 < *(int *)((int)request + 0x60c)) {
      iVar5 = (*(int *)((int)request + 0x608) * 100) / *(int *)((int)request + 0x60c);
    }
    if ((0 < iVar5) && (iVar5 < 100)) {
      _sprintf(status_text,"Received %d%% of %s... ",iVar5,(int)request + 0x500);
      return *(int *)((int)request + 0xd28);
    }
    _sprintf(status_text,"Receiving %s...",(int)request + 0x500);
    return *(int *)((int)request + 0xd28);
  case 5:
    pcVar9 = "Done";
    break;
  default:
    support_trisock_cpp_CSocket_closeSocket_FUN_0059cc40((CSocket *)((int)request + 0xd2c));
    pcVar9 = (char *)((int)request + 0xa18);
  }
  do {
    cVar1 = *pcVar9;
    *status_text = cVar1;
    if (cVar1 == '\0') break;
    cVar1 = pcVar9[1];
    pcVar9 = pcVar9 + 2;
    status_text[1] = cVar1;
    status_text = status_text + 2;
  } while (cVar1 != '\0');
  return *(int *)((int)request + 0xd28);
LAB_0059eab8:
  if (*(int *)((int)request + 0xa10) < *(int *)((int)request + 0xa14)) {
    iVar8 = *(int *)((int)request + 0xa14) - *(int *)((int)request + 0xa10);
    if ((-1 < *(int *)((int)request + 0x60c)) &&
       (iVar6 = *(int *)((int)request + 0x60c) - *(int *)((int)request + 0x608), iVar6 < iVar8)) {
      iVar8 = iVar6;
    }
    if (0 < iVar8) {
      iVar6 = (**(code **)(**(int **)((int)request + 0xd24) + 8))
                        (*(int **)((int)request + 0xd24),iStack_18 + *(int *)((int)request + 0xa10),
                         iVar8);
      if (iVar6 != iVar8) {
        *(uint *)((int)request + 0xd28) = 0xfffffffa;
        support_trisock_cpp_CSocket_closeSocket_FUN_0059cc40((CSocket *)((int)request + 0xd2c));
        goto switchD_0059e373_default;
      }
      *(int *)((int)request + 0x608) = *(int *)((int)request + 0x608) + iVar8;
      *(int *)((int)request + 0xa10) = *(int *)((int)request + 0xa10) + iVar8;
    }
  }
  if (((-1 < *(int *)((int)request + 0x60c)) &&
      (*(int *)((int)request + 0x60c) <= *(int *)((int)request + 0x608))) ||
     (iVar8 = support_trisock_cpp_httpRequestFillBuffer_FUN_0059ed90
                        (request,(uint)(*(int *)((int)request + 0x60c) < 0)), iVar8 == -2)) {
    *(uint *)((int)request + 0xd28) = 5;
    support_trisock_cpp_CSocket_closeSocket_FUN_0059cc40((CSocket *)((int)request + 0xd2c));
    goto switchD_0059e373_default;
  }
  iVar6 = wincore_winrun_cpp_getTime_FUN_005b2420();
  if (0 < iVar6 - iVar5) {
    iVar4 = iVar4 + (iVar6 - iVar5);
  }
  if ((0x1cccc < iVar4) || ((iVar5 = iVar6, iVar8 < 0 && (iVar8 != -4))))
  goto switchD_0059e373_default;
  goto LAB_0059eab8;
}
