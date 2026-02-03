// This file is part of www.nand2tetris.org
// and the book "The Elements of Computing Systems"
// by Nisan and Schocken, MIT Press.
// File name: projects/4/Fill.asm

// Runs an infinite loop that listens to the keyboard input. 
// When a key is pressed (any key), the program blackens the screen,
// i.e. writes "black" in every pixel. When no key is pressed, 
// the screen should be cleared.

// if Keyboard != 0
(CONDST)
@KBD
D=M
@BLACK
D;JNE
@WHITE
D;JEQ

(BLACK)
@i
M=0

(LOOPST1)
@i
D=M
@8192
D=A-D
@CONDST
D;JEQ

@i
D=M
@SCREEN
A=D+A
M=-1
@i
M=M+1
@LOOPST1
0;JMP

(WHITE)
@i
M=0

(LOOPST2)
@i
D=M
@8192
D=A-D
@CONDST
D;JEQ

@i
D=M
@SCREEN
A=D+A
M=0
@i
M=M+1
@LOOPST2
0;JMP