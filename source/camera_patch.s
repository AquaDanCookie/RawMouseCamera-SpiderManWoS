# Raw mouse camera patch 1.1 for Spider-Man: Web of Shadows 1.1, linked at 0xB78A70.
#
# st_x* add raw mouse counts ([ebx+0x118]/[ebx+0x11C]) x MouseSens x K into G_X/G_Y.
# The game's own stick still gets clamp(s, -1, 1) for menus and gestures.
#
# cam_x turns the camera by G_X/G_Y via camera vtable +0x30/+0x34 with dt = 1.0,
# so no turn rate, deadzone or curve applies, then clears the sums.
# snap_p makes the pitch spring jump to its target on frames with mouse pitch input.
        .intel_syntax noprefix
        .text
        .globl _start
_start:

        .equ G_X,     0xB78F00
        .equ G_Y,     0xB78F04
        .equ N_POLL,  0xB78F08
        .equ K_X,     0xB78F10
        .equ K_Y,     0xB78F14
        .equ ONE,     0xB78F18
        .equ NEG1,    0xB78F1C
        .equ NEGZERO, 0xB85A98
        .equ CTRL,    0xB78F20
        .equ FRAMES,  0xB78F24
        .equ SNAP_P,  0xB78F28

.macro STX src, off
        sub     esp, 4
        movss   dword ptr [esp], xmm7
        push    eax
        mov     eax, dword ptr [N_POLL]
        cmp     eax, 4                         # camera has not consumed for 4 polls:
        jb      1f                             # drop stale counts (menus, cutscenes)
        mov     dword ptr [G_X], 0
        mov     dword ptr [G_Y], 0
1:      inc     dword ptr [N_POLL]
        cvtsi2ss xmm7, dword ptr [ebx+0x118]
        mulss   xmm7, dword ptr [ebx+0x178]
        mulss   xmm7, dword ptr [K_X]
        addss   xmm7, dword ptr [G_X]
        movss   dword ptr [G_X], xmm7
        cvtsi2ss xmm7, dword ptr [ebx+0x11c]
        mulss   xmm7, dword ptr [ebx+0x178]
        mulss   xmm7, dword ptr [K_Y]
        addss   xmm7, dword ptr [G_Y]
        movss   dword ptr [G_Y], xmm7
        pop     eax
        movss   xmm7, \src
        minss   xmm7, dword ptr [ONE]
        maxss   xmm7, dword ptr [NEG1]
        movss   dword ptr [ebx+\off], xmm7
        movss   xmm7, dword ptr [esp]
        add     esp, 4
        ret
.endm

.macro STY src, off
        sub     esp, 4
        movss   dword ptr [esp], xmm7
        movss   xmm7, \src
        minss   xmm7, dword ptr [ONE]
        maxss   xmm7, dword ptr [NEG1]
        movss   dword ptr [ebx+\off], xmm7
        movss   xmm7, dword ptr [esp]
        add     esp, 4
        ret
.endm

st_x2:  STX xmm2, 0x1a0      # replaces 9CB3E8
        .balign 16
st_y2:  STY xmm1, 0x1a4      # replaces 9CB427
        .balign 16
st_x3:  STX xmm1, 0x1a0      # replaces 9CB4C2
        .balign 16
st_y3:  STY xmm0, 0x1a4      # replaces 9CB508
        .balign 16

# replaces "test al,al / setne cl" at 9C5426: mouse counts as camera input
cam_active:
        mov     dword ptr [CTRL], esi
        inc     dword ptr [FRAMES]
        mov     byte ptr [SNAP_P], 0
        test    al, al
        setne   cl
        push    eax
        mov     eax, dword ptr [G_X]
        or      eax, dword ptr [G_Y]
        and     eax, 0x7fffffff
        jz      1f
        mov     cl, 1
1:      pop     eax
        ret
        .balign 16

# replaces "movss xmm1,[ebp+0x28]" at 9C548F (esi = camera controller)
cam_x:
        push    eax
        mov     eax, dword ptr [G_X]
        or      eax, dword ptr [G_Y]
        and     eax, 0x7fffffff
        pop     eax
        jnz     2f
        movss   xmm1, dword ptr [ebp+0x28]
        ret
2:      add     esp, 4
        # yaw = -G_X (game sign), honour the yaw invert flag
        movss   xmm0, dword ptr [NEGZERO]
        subss   xmm0, dword ptr [G_X]
        cmp     byte ptr [esi+0x274], 0
        je      3f
        movss   xmm1, dword ptr [NEGZERO]
        subss   xmm1, xmm0
        movaps  xmm0, xmm1
3:      mov     ecx, dword ptr [esi+0x1f4]
        mov     edx, dword ptr [ecx]
        mov     eax, dword ptr [edx+0x30]
        sub     esp, 8
        movss   dword ptr [esp+4], xmm0
        mov     edx, dword ptr [ONE]
        mov     dword ptr [esp], edx          # dt = 1.0 -> angle applied as-is
        call    eax
        # pitch = -G_Y, honour the pitch invert flag
        movss   xmm0, dword ptr [NEGZERO]
        subss   xmm0, dword ptr [G_Y]
        cmp     byte ptr [esi+0x275], 0
        je      4f
        movss   xmm1, dword ptr [NEGZERO]
        subss   xmm1, xmm0
        movaps  xmm0, xmm1
4:      mov     ecx, dword ptr [esi+0x1f4]
        mov     edx, dword ptr [ecx]
        mov     eax, dword ptr [edx+0x34]
        sub     esp, 8
        movss   dword ptr [esp+4], xmm0
        mov     edx, dword ptr [ONE]
        mov     dword ptr [esp], edx
        call    eax
        mov     eax, dword ptr [G_Y]
        and     eax, 0x7fffffff
        jz      5f
        mov     byte ptr [SNAP_P], 1           # mouse moved pitch: skip the pitch spring this frame
5:      mov     dword ptr [G_X], 0
        mov     dword ptr [G_Y], 0
        mov     dword ptr [N_POLL], 0
        jmp     0x9C5802                       # camera function epilogue

# replaces "call 0x7E9B80" (pitch spring step) at 906C48 and 91A7B6; ecx = &spring at camera+0x50.
# Setting the spring's snap byte makes it jump to the target with zero velocity.
snap_p:
        cmp     byte ptr [SNAP_P], 0
        je      1f
        push    eax
        mov     eax, dword ptr [CTRL]
        mov     eax, dword ptr [eax+0x1f4]
        add     eax, 0x50
        cmp     eax, ecx
        jne     2f
        mov     byte ptr [ecx+0x18], 1
        mov     byte ptr [SNAP_P], 0
2:      pop     eax
1:      jmp     0x7E9B80
