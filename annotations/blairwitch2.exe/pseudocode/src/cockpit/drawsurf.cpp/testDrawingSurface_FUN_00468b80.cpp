// Name: cockpit_drawsurf.cpp_testDrawingSurface_FUN_00468b80
// Address: 00468b80
// Address Range: [[00468b80, 004694e0]]
// Convention: __cdecl
// Signature: void __cdecl cockpit_drawsurf_cpp_testDrawingSurface_FUN_00468b80(CBitFont *test_font)

#include "nocturne.h"

void __cdecl cockpit_drawsurf_cpp_testDrawingSurface_FUN_00468b80(CBitFont *test_font)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iStack0000006c;
  int iStack000000b8;
  int iStack000000cc;
  int iStack000001c8;
  int iStack000001cc;
  int in_stack_000001f0;
  int in_stack_000001f8;
  int in_stack_00000208;
  int in_stack_00000224;
  int in_stack_00000230;
  int in_stack_00000234;
  int in_stack_00000264;
  
  if ((0x27f < g_INT_006141b8) && (0x1df < g_INT_006141bc)) {
    cockpit_drawsurf_cpp_CDrawSurface_initFromParent_FUN_00465d30
              ((CDrawSurface *)&stack0xffffff9c,g_INT_006141b8 / 2,g_INT_006141bc / 2,0xc9,0x65,
               (CDrawSurface *)0x0);
    cockpit_drawsurf_cpp_CDrawSurface_initFromParent_FUN_00465d30
              ((CDrawSurface *)&stack0xffffff5c,0xc,8,0x15,0xb,(CDrawSurface *)&stack0xffffff9c);
    cockpit_drawsurf_cpp_CDrawSurface_initFromParent_FUN_00465d30
              ((CDrawSurface *)&stack0xffffff3c,0xbe,0x5f,0x14,10,(CDrawSurface *)&stack0xffffff9c);
    cockpit_drawsurf_cpp_setColorRGB_FUN_004660b0(0x80,0x80,0x80);
    cockpit_drawsurf_cpp_CDrawSurface_fillFullSurface_FUN_00467ac0((CDrawSurface *)&stack0xffffffa8)
    ;
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(7);
    cockpit_drawsurf_cpp_CDrawSurface_drawSurfaceBorder_FUN_004673b0
              ((CDrawSurface *)&stack0xffffffa8);
    cockpit_drawsurf_cpp_CDrawSurface_drawClippedLine_FUN_00466820
              ((CDrawSurface *)&stack0xffffffa8,0,0,200,100);
    cockpit_drawsurf_cpp_CDrawSurface_drawCircle_FUN_004665c0
              ((CDrawSurface *)&stack0xffffffbc,100,0x32,100);
    cockpit_drawsurf_cpp_CDrawSurface_drawCircle_FUN_004665c0
              ((CDrawSurface *)&stack0xffffffcc,100,0x32,0x32);
    cockpit_drawsurf_cpp_CDrawSurface_drawCircleFromTopLeft_FUN_004666b0
              ((CDrawSurface *)&stack0xffffffdc,0,0,0x32);
    cockpit_drawsurf_cpp_CDrawSurface_drawCircleFromTopRight_FUN_004666e0
              ((CDrawSurface *)&stack0xffffffec,200,0,0x32);
    cockpit_drawsurf_cpp_CDrawSurface_drawCircleFromBottomLeft_FUN_00466710
              ((CDrawSurface *)&stack0xfffffffc,0,100,0x32);
    cockpit_drawsurf_cpp_CDrawSurface_drawCircleFromBottomRight_FUN_00466740
              ((CDrawSurface *)&stack0x0000000c,200,100,0x32);
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xf9);
    cockpit_drawsurf_cpp_setCurrentFont_FUN_00466350((CBitFont *)0x0);
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x0000001c,5,2,"Hello");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x0000002c,-5,0x11,"Hello");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x0000003c,0xb9,0x11,"Hello\nworld\n...");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredWrapper_FUN_00468410
              ((CDrawSurface *)&stack0x0000004c,100,0x11,"+");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInBoundsWrapper_FUN_00468680
              ((CDrawSurface *)&stack0x0000005c,0x5c,0x6c,0x20,"+");
    cockpit_drawsurf_cpp_setCurrentFont_FUN_00466350(test_font);
    test_font->rendering_ready = 0;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x00000070,5,0x2a,"Hello");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x00000080,-5,0x39,"Hello");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x00000090,0xb9,0x39,"Hello");
    test_font->rendering_ready = 1;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x000000a0,-5,0x48,"Hello");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedWrapper_FUN_00468270
              ((CDrawSurface *)&stack0x000000b0,0xb9,0x48,"Hello");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredWrapper_FUN_00468410
              ((CDrawSurface *)&stack0x000000c0,100,0x48,"+");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInBoundsWrapper_FUN_00468680
              ((CDrawSurface *)&stack0x000000d0,0x5c,0x6c,0x57,"+");
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xff);
    iStack0000006c = 0x468e4a;
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000000e4,100,0x14);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000000f0,100,0x23);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000000fc,100,0x4f);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x00000108,100,0x5e);
    cockpit_drawsurf_cpp_setColorRGB_FUN_004660b0(0xff,0,0);
    cockpit_drawsurf_cpp_CDrawSurface_fillFullSurface_FUN_00467ac0((CDrawSurface *)&stack0x000000e0)
    ;
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xfb);
    cockpit_drawsurf_cpp_CDrawSurface_drawSurfaceBorder_FUN_004673b0
              ((CDrawSurface *)&stack0x000000e0);
    cockpit_drawsurf_cpp_CDrawSurface_drawClippedLine_FUN_00466820
              ((CDrawSurface *)&stack0x000000e0,-0x15,-0xb,0x29,0x15);
    iStack000000b8 = 0x468edd;
    cockpit_drawsurf_cpp_CDrawSurface_drawCircle_FUN_004665c0
              ((CDrawSurface *)&stack0x000000f4,10,5,6);
    iStack000000cc = 0x468eee;
    cockpit_drawsurf_cpp_setColorRGB_FUN_004660b0(0,0,0xff);
    cockpit_drawsurf_cpp_CDrawSurface_fillFullSurface_FUN_00467ac0((CDrawSurface *)&stack0x000000f0)
    ;
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xfb);
    cockpit_drawsurf_cpp_CDrawSurface_drawSurfaceBorder_FUN_004673b0
              ((CDrawSurface *)&stack0x000000f0);
    cockpit_drawsurf_cpp_CDrawSurface_drawClippedLine_FUN_00466820
              ((CDrawSurface *)&stack0x000000f0,0,0,0x13,9);
    iVar2 = g_INT_006141bc / 2 + 0x66;
    iVar4 = g_INT_006141bc - iVar2;
    iVar1 = test_font->current_line_height;
    cockpit_drawsurf_cpp_CDrawSurface_initFromParent_FUN_00465d30
              ((CDrawSurface *)&stack0x00000184,g_INT_006141b8 / 2,iVar2,0xc9,iVar4,
               (CDrawSurface *)0x0);
    cockpit_drawsurf_cpp_setColorRGB_FUN_004660b0(0x80,0x80,0x80);
    cockpit_drawsurf_cpp_CDrawSurface_fillFullSurface_FUN_00467ac0((CDrawSurface *)&stack0x00000190)
    ;
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(7);
    cockpit_drawsurf_cpp_CDrawSurface_drawSurfaceBorder_FUN_004673b0
              ((CDrawSurface *)&stack0x00000190);
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xf9);
    cockpit_drawsurf_cpp_setCurrentFont_FUN_00466350(test_font);
    test_font->rendering_ready = 1;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedPrintf_FUN_004682a0
              ((CDrawSurface *)&stack0x00000190,1,1,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedVariantPrintf_FUN_00468370
              ((CDrawSurface *)&stack0x00000190,199,1,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredPrintf_FUN_00468440
              ((CDrawSurface *)&stack0x00000190,100,1,"%s");
    iVar2 = iVar1 + 1;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedVCenteredPrintf_FUN_00468510
              ((CDrawSurface *)&stack0x00000190,100,iVar2,"%s");
    iVar3 = iVar1 * 2;
    iStack000001c8 = iVar3 + 1;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredBothPrintf_FUN_004685e0
              ((CDrawSurface *)&stack0x00000190,100,iStack000001c8,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInBoundsPrintf_FUN_004686b0
              ((CDrawSurface *)&stack0x00000190,0x32,0x96,iVar4 + iVar1 * -3,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInAreaPrintf_FUN_00468790
              ((CDrawSurface *)&stack0x00000190,100,(iVar4 - iVar3) + -0x32,(iVar4 - iVar3) + 0x32,
               "%s");
    iVar4 = iVar4 - iVar1;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInAreaWithWidthPrintf_FUN_00468880
              ((CDrawSurface *)&stack0x00000190,0x32,0x96,iVar4 + -0x32,iVar4 + 0x32,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredFullSurfacePrintf_FUN_00468a90
              ((CDrawSurface *)&stack0x00000190,"%s");
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xfb);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360((CDrawSurface *)&stack0x00000190,1,1);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360((CDrawSurface *)&stack0x0000019c,199,1)
    ;
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360((CDrawSurface *)&stack0x000001a8,100,1)
    ;
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001b4,100,iVar2);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001c0,100,in_stack_000001f8);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001cc,100,in_stack_000001f0);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001d8,100,in_stack_00000208);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001e4,100,iVar4);
    iVar3 = g_INT_006141bc / 2 + 0x66;
    iVar4 = g_INT_006141bc - iVar3;
    cockpit_drawsurf_cpp_CDrawSurface_initFromParent_FUN_00465d30
              ((CDrawSurface *)&stack0x000001b0,g_INT_006141b8 / 2 + -0xca,iVar3,0xc9,iVar4,
               (CDrawSurface *)0x0);
    cockpit_drawsurf_cpp_setColorRGB_FUN_004660b0(0x80,0x80,0x80);
    cockpit_drawsurf_cpp_CDrawSurface_fillFullSurface_FUN_00467ac0((CDrawSurface *)&stack0x000001bc)
    ;
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(7);
    cockpit_drawsurf_cpp_CDrawSurface_drawSurfaceBorder_FUN_004673b0
              ((CDrawSurface *)&stack0x000001bc);
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xf9);
    cockpit_drawsurf_cpp_setCurrentFont_FUN_00466350((CBitFont *)0x0);
    test_font->rendering_ready = 1;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedPrintf_FUN_004682a0
              ((CDrawSurface *)&stack0x000001bc,1,1,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedVariantPrintf_FUN_00468370
              ((CDrawSurface *)&stack0x000001bc,199,1,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredPrintf_FUN_00468440
              ((CDrawSurface *)&stack0x000001bc,100,1,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextRightAlignedVCenteredPrintf_FUN_00468510
              ((CDrawSurface *)&stack0x000001bc,100,iVar2,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredBothPrintf_FUN_004685e0
              ((CDrawSurface *)&stack0x000001bc,100,in_stack_00000234,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInBoundsPrintf_FUN_004686b0
              ((CDrawSurface *)&stack0x000001bc,0x32,0x96,iVar4 - in_stack_00000224,"%s");
    in_stack_00000230 = iVar4 - in_stack_00000230;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInAreaPrintf_FUN_00468790
              ((CDrawSurface *)&stack0x000001bc,100,in_stack_00000230 + -0x32,
               in_stack_00000230 + 0x32,"%s");
    iVar4 = iVar4 - iVar1;
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredInAreaWithWidthPrintf_FUN_00468880
              ((CDrawSurface *)&stack0x000001bc,0x32,0x96,iVar4 + -0x32,iVar4 + 0x32,"%s");
    cockpit_drawsurf_cpp_CDrawSurface_drawTextCenteredFullSurfacePrintf_FUN_00468a90
              ((CDrawSurface *)&stack0x000001bc,"%s");
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(0xfb);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360((CDrawSurface *)&stack0x000001bc,1,1);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360((CDrawSurface *)&stack0x000001c8,199,1)
    ;
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360((CDrawSurface *)&stack0x000001d4,100,1)
    ;
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001e0,100,iVar2);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001ec,100,in_stack_00000264);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x000001f8,100,in_stack_00000264);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x00000204,100,in_stack_00000230);
    cockpit_drawsurf_cpp_CDrawSurface_plotPixel_FUN_00466360
              ((CDrawSurface *)&stack0x00000210,100,iVar4);
    iStack000001cc = 0x4694c6;
    cockpit_drawsurf_cpp_setColor_FUN_00465ea0(4);
    iStack000001cc = 0x4694d3;
    cockpit_drawsurf_cpp_CDrawSurface_drawAnimatedFullSurface_FUN_004677e0
              ((CDrawSurface *)&stack0x0000021c);
    return;
  }
  return;
}
