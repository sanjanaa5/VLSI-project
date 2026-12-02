* post-layout library (extracted capacitances included)
.subckt inv y a vdd Gnd

.option scale=0.01u

M1000 y a vdd vdd CMOSP w=216 l=18
+  ad=17496 pd=594 as=15552 ps=576
M1001 y a Gnd Gnd CMOSN w=90 l=18
+  ad=7290 pd=342 as=6480 ps=324
C0 vdd y 0.14fF
C1 a y 0.07fF
C2 a Gnd 0.02fF
C3 y Gnd 0.05fF
C4 vdd a 0.08fF
C6 y Gnd 0.18fF
C7 a Gnd 0.43fF
C8 vdd Gnd 0.16fF
.ends inv

.subckt nand2 y a b vdd Gnd

.option scale=0.01u

M1000 y a vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=33048 ps=1170
M1001 vdd b y vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1002 a_16_9# a Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=12960 ps=504
M1003 y b a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
C0 b Gnd 0.02fF
C1 vdd b 0.08fF
C2 a b 0.25fF
C3 y Gnd 0.05fF
C4 vdd y 0.36fF
C5 a Gnd 0.02fF
C6 b y 0.13fF
C7 vdd a 0.08fF
C9 y Gnd 0.16fF
C10 b Gnd 0.38fF
C11 a Gnd 0.38fF
C12 vdd Gnd 0.20fF
.ends nand2

.subckt nand3 y a b c vdd Gnd

.option scale=0.01u

M1000 y a vdd vdd CMOSP w=216 l=18
+  ad=31104 pd=1152 as=29160 ps=1134
M1001 vdd b y vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1002 y c vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1003 a_16_9# a Gnd Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=19440 ps=684
M1004 a_25_9# b a_16_9# Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1005 y c a_25_9# Gnd CMOSN w=270 l=18
+  ad=21870 pd=702 as=0 ps=0
C0 vdd c 0.08fF
C1 a Gnd 0.02fF
C2 vdd y 0.64fF
C3 b Gnd 0.02fF
C4 b c 0.21fF
C5 b y 0.06fF
C6 vdd a 0.08fF
C7 c Gnd 0.02fF
C8 vdd b 0.08fF
C9 y Gnd 0.05fF
C10 c y 0.13fF
C11 a b 0.21fF
C13 y Gnd 0.14fF
C14 c Gnd 0.32fF
C15 b Gnd 0.32fF
C16 a Gnd 0.32fF
C17 vdd Gnd 0.25fF
.ends nand3

.subckt nand4 y a b c d vdd Gnd

.option scale=0.01u

M1000 y a vdd vdd CMOSP w=216 l=18
+  ad=27216 pd=1116 as=46656 ps=1728
M1001 vdd b y vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1002 y c vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1003 vdd d y vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1004 a_16_9# a Gnd Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=25920 ps=864
M1005 a_25_9# b a_16_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1006 a_34_9# c a_25_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1007 y d a_34_9# Gnd CMOSN w=360 l=18
+  ad=29160 pd=882 as=0 ps=0
C0 y Gnd 0.05fF
C1 c Gnd 0.02fF
C2 vdd d 0.08fF
C3 vdd b 0.08fF
C4 vdd y 0.90fF
C5 vdd c 0.08fF
C6 a b 0.18fF
C7 a Gnd 0.02fF
C8 d y 0.13fF
C9 b y 0.06fF
C10 c d 0.18fF
C11 b c 0.18fF
C12 vdd a 0.08fF
C13 d Gnd 0.02fF
C14 c y 0.06fF
C15 b Gnd 0.02fF
C17 y Gnd 0.12fF
C18 d Gnd 0.26fF
C19 c Gnd 0.26fF
C20 b Gnd 0.26fF
C21 a Gnd 0.26fF
C22 vdd Gnd 0.29fF
.ends nand4

.subckt nand5 y a b c d e vdd Gnd

.option scale=0.01u

M1000 y a vdd vdd CMOSP w=216 l=18
+  ad=44712 pd=1710 as=42768 ps=1692
M1001 vdd b y vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1002 y c vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1003 vdd d y vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1004 y e vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1005 a_16_9# a Gnd Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=32400 ps=1044
M1006 a_25_9# b a_16_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1007 a_34_9# c a_25_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1008 a_43_9# d a_34_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1009 y e a_43_9# Gnd CMOSN w=450 l=18
+  ad=36450 pd=1062 as=0 ps=0
C0 y Gnd 0.05fF
C1 d Gnd 0.02fF
C2 vdd e 0.08fF
C3 vdd c 0.08fF
C4 vdd y 1.18fF
C5 vdd d 0.08fF
C6 a y 0.01fF
C7 b c 0.15fF
C8 a Gnd 0.02fF
C9 b y 0.13fF
C10 b Gnd 0.02fF
C11 vdd a 0.08fF
C12 vdd b 0.08fF
C13 e y 0.20fF
C14 d e 0.15fF
C15 c y 0.13fF
C16 c d 0.15fF
C17 a b 0.15fF
C18 e Gnd 0.02fF
C19 d y 0.13fF
C20 c Gnd 0.02fF
C22 y Gnd 0.09fF
C23 e Gnd 0.20fF
C24 d Gnd 0.20fF
C25 c Gnd 0.20fF
C26 b Gnd 0.20fF
C27 a Gnd 0.20fF
C28 vdd Gnd 0.34fF
.ends nand5

.subckt xor2 y a b vdd Gnd

.option scale=0.01u

M1000 y s1 vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=132192 ps=4680
M1001 vdd s2 y vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1002 x4/a_16_9# s1 Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=51840 ps=2016
M1003 y s2 x4/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1004 s2 b vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1005 vdd m s2 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1006 x3/a_16_9# b Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1007 s2 m x3/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1008 s1 a vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1009 vdd m s1 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1010 x2/a_16_9# a Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1011 s1 m x2/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1012 m a vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1013 vdd b m vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1014 x1/a_16_9# a Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1015 m b x1/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
C0 a vdd 0.66fF
C1 s1 Gnd 0.08fF
C2 s2 vdd 1.30fF
C3 m a 0.89fF
C4 m vdd 1.64fF
C5 b a 0.63fF
C6 m s2 0.40fF
C7 y vdd 0.97fF
C8 b vdd 0.66fF
C9 y s2 0.37fF
C10 b s2 0.33fF
C11 b m 1.21fF
C12 s1 a 0.33fF
C13 s1 vdd 1.30fF
C14 a Gnd 0.05fF
C15 s1 s2 0.62fF
C16 s1 m 0.47fF
C17 s2 Gnd 0.08fF
C18 m Gnd 0.10fF
C19 s1 y 0.33fF
C20 b s1 0.15fF
C21 y Gnd 0.05fF
C22 b Gnd 0.05fF
C23 a Gnd 1.44fF
C24 m Gnd 1.07fF
C25 b Gnd 1.44fF
C27 y Gnd 0.32fF
C28 s2 Gnd 0.71fF
C29 s1 Gnd 0.70fF
C30 vdd Gnd 1.44fF
.ends xor2

.subckt sumbit p c s vdd Gnd

.option scale=0.01u

M1000 s s1 vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=132192 ps=4680
M1001 vdd s2 s vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1002 x4/a_16_9# s1 Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=51840 ps=2016
M1003 s s2 x4/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1004 s2 c vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1005 vdd m s2 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1006 x3/a_16_9# c Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1007 s2 m x3/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1008 s1 p vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1009 vdd m s1 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1010 x2/a_16_9# p Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1011 s1 m x2/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1012 m p vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1013 vdd c m vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1014 x1/a_16_9# p Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1015 m c x1/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
C0 s1 m 0.47fF
C1 vdd m 1.64fF
C2 s1 vdd 1.30fF
C3 m p 0.89fF
C4 s1 p 0.33fF
C5 vdd p 0.66fF
C6 c Gnd 0.05fF
C7 Gnd m 0.10fF
C8 s1 Gnd 0.08fF
C9 c s2 0.33fF
C10 Gnd p 0.05fF
C11 s1 s 0.33fF
C12 vdd s 0.97fF
C13 m s2 0.40fF
C14 s1 s2 0.62fF
C15 vdd s2 1.30fF
C16 Gnd s 0.05fF
C17 c m 1.21fF
C18 c s1 0.15fF
C19 c vdd 0.66fF
C20 Gnd s2 0.08fF
C21 c p 0.63fF
C22 s s2 0.37fF
C23 p Gnd 1.44fF
C24 m Gnd 1.07fF
C25 c Gnd 1.44fF
C27 s Gnd 0.32fF
C28 s2 Gnd 0.71fF
C29 s1 Gnd 0.70fF
C30 vdd Gnd 1.44fF
.ends sumbit

.subckt cla p0 p1 p2 p3 g0 g1 g2 g3 c0 c1 c2 c3 c4 vdd Gnd

.option scale=0.01u

M1000 c4 n4a vdd vdd CMOSP w=216 l=18
+  ad=44712 pd=1710 as=569592 ps=21258
M1001 vdd n4b c4 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1002 c4 n4c vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1003 vdd n4d c4 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1004 c4 gb3 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1005 c4/a_16_9# n4a Gnd Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=311040 ps=11232
M1006 c4/a_25_9# n4b c4/a_16_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1007 c4/a_34_9# n4c c4/a_25_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1008 c4/a_43_9# n4d c4/a_34_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1009 c4 gb3 c4/a_43_9# Gnd CMOSN w=450 l=18
+  ad=36450 pd=1062 as=0 ps=0
M1010 n4d p3 vdd vdd CMOSP w=216 l=18
+  ad=44712 pd=1710 as=0 ps=0
M1011 vdd p2 n4d vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1012 n4d p1 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1013 vdd p0 n4d vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1014 n4d c0 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1015 n4d/a_16_9# p3 Gnd Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1016 n4d/a_25_9# p2 n4d/a_16_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1017 n4d/a_34_9# p1 n4d/a_25_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1018 n4d/a_43_9# p0 n4d/a_34_9# Gnd CMOSN w=450 l=18
+  ad=28350 pd=1026 as=0 ps=0
M1019 n4d c0 n4d/a_43_9# Gnd CMOSN w=450 l=18
+  ad=36450 pd=1062 as=0 ps=0
M1020 n4c p3 vdd vdd CMOSP w=216 l=18
+  ad=27216 pd=1116 as=0 ps=0
M1021 vdd p2 n4c vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1022 n4c p1 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1023 vdd g0 n4c vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1024 n4c/a_16_9# p3 Gnd Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1025 n4c/a_25_9# p2 n4c/a_16_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1026 n4c/a_34_9# p1 n4c/a_25_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1027 n4c g0 n4c/a_34_9# Gnd CMOSN w=360 l=18
+  ad=29160 pd=882 as=0 ps=0
M1028 n4b p3 vdd vdd CMOSP w=216 l=18
+  ad=31104 pd=1152 as=0 ps=0
M1029 vdd p2 n4b vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1030 n4b g1 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1031 n4b/a_16_9# p3 Gnd Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1032 n4b/a_25_9# p2 n4b/a_16_9# Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1033 n4b g1 n4b/a_25_9# Gnd CMOSN w=270 l=18
+  ad=21870 pd=702 as=0 ps=0
M1034 n4a p3 vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1035 vdd g2 n4a vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1036 n4a/a_16_9# p3 Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1037 n4a g2 n4a/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1038 gb3 g3 vdd vdd CMOSP w=216 l=18
+  ad=17496 pd=594 as=0 ps=0
M1039 gb3 g3 Gnd Gnd CMOSN w=90 l=18
+  ad=7290 pd=342 as=0 ps=0
M1040 c3 n3a vdd vdd CMOSP w=216 l=18
+  ad=27216 pd=1116 as=0 ps=0
M1041 vdd n3b c3 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1042 c3 n3c vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1043 vdd gb2 c3 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1044 c3/a_16_9# n3a Gnd Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1045 c3/a_25_9# n3b c3/a_16_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1046 c3/a_34_9# n3c c3/a_25_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1047 c3 gb2 c3/a_34_9# Gnd CMOSN w=360 l=18
+  ad=29160 pd=882 as=0 ps=0
M1048 n3c p2 vdd vdd CMOSP w=216 l=18
+  ad=27216 pd=1116 as=0 ps=0
M1049 vdd p1 n3c vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1050 n3c p0 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1051 vdd c0 n3c vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1052 n3c/a_16_9# p2 Gnd Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1053 n3c/a_25_9# p1 n3c/a_16_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1054 n3c/a_34_9# p0 n3c/a_25_9# Gnd CMOSN w=360 l=18
+  ad=22680 pd=846 as=0 ps=0
M1055 n3c c0 n3c/a_34_9# Gnd CMOSN w=360 l=18
+  ad=29160 pd=882 as=0 ps=0
M1056 n3b p2 vdd vdd CMOSP w=216 l=18
+  ad=31104 pd=1152 as=0 ps=0
M1057 vdd p1 n3b vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1058 n3b g0 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1059 n3b/a_16_9# p2 Gnd Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1060 n3b/a_25_9# p1 n3b/a_16_9# Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1061 n3b g0 n3b/a_25_9# Gnd CMOSN w=270 l=18
+  ad=21870 pd=702 as=0 ps=0
M1062 n3a p2 vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1063 vdd g1 n3a vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1064 n3a/a_16_9# p2 Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1065 n3a g1 n3a/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1066 gb2 g2 vdd vdd CMOSP w=216 l=18
+  ad=17496 pd=594 as=0 ps=0
M1067 gb2 g2 Gnd Gnd CMOSN w=90 l=18
+  ad=7290 pd=342 as=0 ps=0
M1068 c2 n2a vdd vdd CMOSP w=216 l=18
+  ad=31104 pd=1152 as=0 ps=0
M1069 vdd n2b c2 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1070 c2 gb1 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1071 c2/a_16_9# n2a Gnd Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1072 c2/a_25_9# n2b c2/a_16_9# Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1073 c2 gb1 c2/a_25_9# Gnd CMOSN w=270 l=18
+  ad=21870 pd=702 as=0 ps=0
M1074 n2b p1 vdd vdd CMOSP w=216 l=18
+  ad=31104 pd=1152 as=0 ps=0
M1075 vdd p0 n2b vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1076 n2b c0 vdd vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1077 n2b/a_16_9# p1 Gnd Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1078 n2b/a_25_9# p0 n2b/a_16_9# Gnd CMOSN w=270 l=18
+  ad=17010 pd=666 as=0 ps=0
M1079 n2b c0 n2b/a_25_9# Gnd CMOSN w=270 l=18
+  ad=21870 pd=702 as=0 ps=0
M1080 n2a p1 vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1081 vdd g0 n2a vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1082 n2a/a_16_9# p1 Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1083 n2a g0 n2a/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1084 gb1 g1 vdd vdd CMOSP w=216 l=18
+  ad=17496 pd=594 as=0 ps=0
M1085 gb1 g1 Gnd Gnd CMOSN w=90 l=18
+  ad=7290 pd=342 as=0 ps=0
M1086 c1 n1a vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1087 vdd gb0 c1 vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1088 c1/a_16_9# n1a Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1089 c1 gb0 c1/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1090 n1a p0 vdd vdd CMOSP w=216 l=18
+  ad=13608 pd=558 as=0 ps=0
M1091 vdd c0 n1a vdd CMOSP w=216 l=18
+  ad=0 pd=0 as=0 ps=0
M1092 n1a/a_16_9# p0 Gnd Gnd CMOSN w=180 l=18
+  ad=11340 pd=486 as=0 ps=0
M1093 n1a c0 n1a/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1094 gb0 g0 vdd vdd CMOSP w=216 l=18
+  ad=17496 pd=594 as=0 ps=0
M1095 gb0 g0 Gnd Gnd CMOSN w=90 l=18
+  ad=7290 pd=342 as=0 ps=0
C0 c0 n3a 0.19fF
C1 p1 g3 0.10fF
C2 n1a gb0 0.68fF
C3 Gnd n3c 0.08fF
C4 n4a g0 0.09fF
C5 vdd n3a 1.30fF
C6 n3c c3 0.43fF
C7 p2 p1 2.50fF
C8 p0 gb1 0.19fF
C9 n4b p0 0.09fF
C10 gb3 p1 0.09fF
C11 n4a c0 0.09fF
C12 Gnd p3 0.10fF
C13 p1 g1 0.38fF
C14 g2 n3c 0.19fF
C15 gb3 c4 0.45fF
C16 n4d Gnd 0.08fF
C17 vdd n4a 1.30fF
C18 p0 n3b 0.19fF
C19 p2 gb2 0.62fF
C20 n1a c1 0.33fF
C21 g0 gb1 0.19fF
C22 n4b g0 0.09fF
C23 g1 gb2 0.19fF
C24 Gnd g3 0.02fF
C25 p3 g2 0.67fF
C26 Gnd n1a 0.08fF
C27 n2a gb1 0.19fF
C28 g0 n3b 0.57fF
C29 c0 gb1 0.44fF
C30 n4b c0 0.32fF
C31 n4c p0 0.20fF
C32 Gnd p2 0.14fF
C33 gb3 Gnd 0.08fF
C34 g1 c2 0.09fF
C35 p2 c3 0.10fF
C36 Gnd g1 0.07fF
C37 g2 g3 0.09fF
C38 vdd gb1 0.79fF
C39 vdd n4b 1.55fF
C40 p1 gb2 0.57fF
C41 c0 n3b 0.19fF
C42 p0 n3c 0.62fF
C43 g1 c3 0.09fF
C44 gb0 c1 0.40fF
C45 n4c g0 0.37fF
C46 p2 g2 0.28fF
C47 n2b g1 0.19fF
C48 vdd n3b 1.55fF
C49 gb3 g2 0.09fF
C50 Gnd gb0 0.08fF
C51 p3 p0 0.38fF
C52 g1 g2 0.19fF
C53 g0 n3c 0.19fF
C54 p1 c2 0.10fF
C55 n4c c0 0.09fF
C56 Gnd p1 0.14fF
C57 n4d p0 0.23fF
C58 n3a n3b 0.82fF
C59 c4 Gnd 0.05fF
C60 p1 c3 0.09fF
C61 vdd n4c 1.83fF
C62 n4a n4b 0.49fF
C63 c0 n3c 0.64fF
C64 p3 g0 0.28fF
C65 p1 n2b 0.50fF
C66 p0 g3 0.09fF
C67 Gnd gb2 0.08fF
C68 p1 g2 0.72fF
C69 vdd n3c 1.83fF
C70 p0 n1a 0.51fF
C71 gb2 c3 0.46fF
C72 Gnd c1 0.05fF
C73 p2 p0 0.56fF
C74 p3 c0 0.38fF
C75 gb3 p0 0.09fF
C76 n4d c0 0.45fF
C77 n3a n3c 0.09fF
C78 g0 g3 0.09fF
C79 p0 g1 1.14fF
C80 Gnd c2 0.05fF
C81 g2 gb2 0.52fF
C82 vdd p3 1.32fF
C83 g0 n1a 0.19fF
C84 n4a n4c 0.09fF
C85 vdd n4d 2.09fF
C86 Gnd c3 0.05fF
C87 p2 g0 0.47fF
C88 c0 g3 0.09fF
C89 n2b c2 0.16fF
C90 gb3 g0 0.09fF
C91 Gnd n2b 0.08fF
C92 g0 g1 1.23fF
C93 p0 gb0 0.20fF
C94 c0 n1a 0.69fF
C95 vdd g3 0.36fF
C96 Gnd g2 0.05fF
C97 p2 c0 0.56fF
C98 p1 p0 1.78fF
C99 vdd n1a 1.30fF
C100 g2 c3 0.09fF
C101 g1 n2a 0.19fF
C102 gb3 c0 0.09fF
C103 c0 g1 0.19fF
C104 n4a p3 0.42fF
C105 vdd p2 2.76fF
C106 g0 gb0 0.56fF
C107 n4a n4d 0.09fF
C108 vdd gb3 0.79fF
C109 n4b n4c 0.41fF
C110 p0 gb2 0.19fF
C111 vdd g1 1.03fF
C112 p1 g0 1.70fF
C113 p2 n3a 0.77fF
C114 p0 c1 0.09fF
C115 c0 gb0 0.09fF
C116 g1 n3a 0.59fF
C117 p1 n2a 0.66fF
C118 p1 c0 0.56fF
C119 g0 gb2 0.19fF
C120 p0 c2 0.09fF
C121 vdd gb0 0.80fF
C122 Gnd p0 0.10fF
C123 n3b n3c 0.75fF
C124 n4a p2 0.09fF
C125 n4b p3 0.51fF
C126 vdd p1 2.38fF
C127 p0 c3 0.09fF
C128 g0 c1 0.09fF
C129 n4b n4d 0.09fF
C130 n4a gb3 0.57fF
C131 vdd c4 1.50fF
C132 c0 gb2 0.19fF
C133 n4a g1 0.09fF
C134 p0 n2b 0.35fF
C135 p1 n3a 0.19fF
C136 g0 c2 0.09fF
C137 Gnd g0 0.10fF
C138 p0 g2 0.19fF
C139 vdd gb2 0.60fF
C140 c0 c1 0.10fF
C141 g0 c3 0.09fF
C142 n2a c2 0.33fF
C143 Gnd n2a 0.08fF
C144 n2b g0 0.19fF
C145 c0 c2 0.09fF
C146 vdd c1 0.97fF
C147 Gnd c0 0.10fF
C148 n3a gb2 0.19fF
C149 n4a p1 0.09fF
C150 n4c p3 0.42fF
C151 n4b p2 0.35fF
C152 g0 g2 0.19fF
C153 c0 c3 0.09fF
C154 vdd c2 0.96fF
C155 n4c n4d 0.47fF
C156 n4a c4 0.34fF
C157 n2b n2a 0.71fF
C158 g1 gb1 0.44fF
C159 n4b g1 0.40fF
C160 c0 n2b 0.64fF
C161 p2 n3b 0.51fF
C162 vdd c3 1.51fF
C163 c0 g2 0.72fF
C164 Gnd n3a 0.08fF
C165 vdd n2b 1.55fF
C166 g1 n3b 0.19fF
C167 n3a c3 0.33fF
C168 vdd g2 0.70fF
C169 p1 gb1 0.40fF
C170 n4b p1 0.38fF
C171 n4c p2 0.26fF
C172 n4d p3 0.34fF
C173 g2 n3a 0.19fF
C174 n4a Gnd 0.08fF
C175 n4b c4 0.23fF
C176 p0 g0 0.28fF
C177 p2 n3c 0.51fF
C178 p1 n3b 0.35fF
C179 g1 n3c 0.19fF
C180 p0 n2a 0.19fF
C181 p0 c0 3.33fF
C182 n4a g2 0.48fF
C183 p3 p2 2.01fF
C184 n3b gb2 0.19fF
C185 n4c p1 0.53fF
C186 vdd p0 1.82fF
C187 n4d p2 0.23fF
C188 p3 g1 0.19fF
C189 gb1 c2 0.48fF
C190 Gnd gb1 0.08fF
C191 n4d gb3 0.29fF
C192 n4c c4 0.50fF
C193 n4b Gnd 0.08fF
C194 g0 n2a 0.56fF
C195 c0 g0 0.28fF
C196 p0 n3a 0.19fF
C197 p1 n3c 0.35fF
C198 p2 g3 0.01fF
C199 Gnd n3b 0.08fF
C200 n2b gb1 0.70fF
C201 vdd g0 1.36fF
C202 c0 n2a 0.19fF
C203 gb3 g3 0.39fF
C204 g1 g3 0.09fF
C205 n3b c3 0.16fF
C206 p3 p1 0.67fF
C207 n3c gb2 0.69fF
C208 g0 n3a 0.19fF
C209 vdd n2a 1.30fF
C210 n4a p0 0.09fF
C211 gb3 p2 0.44fF
C212 n4d p1 0.50fF
C213 vdd c0 1.33fF
C214 p2 g1 1.31fF
C215 g2 n3b 0.19fF
C216 n4c Gnd 0.08fF
C217 n4d c4 0.23fF
C218 gb3 g1 0.09fF
C219 gb0 Gnd 0.74fF
C220 n1a Gnd 0.70fF
C221 c2 Gnd 0.28fF
C222 gb1 Gnd 0.68fF
C223 n2b Gnd 0.60fF
C224 n2a Gnd 0.64fF
C225 n3c Gnd 0.49fF
C226 n3a Gnd 0.58fF
C227 g3 Gnd 1.29fF
C228 g1 Gnd 1.99fF
C229 g0 Gnd 2.24fF
C230 c0 Gnd 1.85fF
C231 p0 Gnd 1.85fF
C232 p1 Gnd 2.42fF
C233 p2 Gnd 2.42fF
C234 p3 Gnd 1.85fF
C236 c4 Gnd 0.22fF
C237 gb3 Gnd 0.57fF
C238 n4d Gnd 0.39fF
C239 n4c Gnd 0.43fF
C240 n4b Gnd 0.48fF
C241 n4a Gnd 0.52fF
C242 vdd Gnd 4.86fF
.ends cla

.subckt dff D CLK Q vdd Gnd

.option scale=0.01u

M1000 s/a_16_45# X vdd vdd CMOSP w=432 l=18
+  ad=27216 pd=990 as=77760 ps=2592
M1001 Q CLKB s/a_16_45# vdd CMOSP w=432 l=18
+  ad=69984 pd=1188 as=0 ps=0
M1002 s/a_16_9# X Gnd Gnd CMOSN w=180 l=18
+  ad=25920 pd=648 as=32400 ps=1332
M1003 Q CLK s/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1004 m/a_16_45# D vdd vdd CMOSP w=432 l=18
+  ad=27216 pd=990 as=0 ps=0
M1005 X CLK m/a_16_45# vdd CMOSP w=432 l=18
+  ad=69984 pd=1188 as=0 ps=0
M1006 m/a_16_9# D Gnd Gnd CMOSN w=180 l=18
+  ad=25920 pd=648 as=0 ps=0
M1007 X CLKB m/a_16_9# Gnd CMOSN w=180 l=18
+  ad=14580 pd=522 as=0 ps=0
M1008 CLKB CLK vdd vdd CMOSP w=216 l=18
+  ad=17496 pd=594 as=0 ps=0
M1009 CLKB CLK Gnd Gnd CMOSN w=90 l=18
+  ad=7290 pd=342 as=0 ps=0
C0 X CLK 0.22fF
C1 vdd CLK 1.16fF
C2 D Gnd 0.02fF
C3 X Gnd 0.08fF
C4 D m/a_16_45# 0.03fF
C5 D CLKB 0.10fF
C6 X CLKB 0.88fF
C7 CLKB vdd 1.22fF
C8 D vdd 0.32fF
C9 X vdd 0.89fF
C10 Q CLK 0.35fF
C11 CLKB s/a_16_45# 0.03fF
C12 Q Gnd 0.05fF
C13 CLKB Q 0.03fF
C14 CLK Gnd 0.05fF
C15 CLK m/a_16_45# 0.03fF
C16 CLKB CLK 1.14fF
C17 X s/a_16_45# 0.03fF
C18 CLKB Gnd 0.08fF
C19 vdd Q 0.57fF
C20 D CLK 0.33fF
C21 D Gnd 0.40fF
C23 CLK Gnd 0.83fF
C24 Q Gnd 0.12fF
C25 CLKB Gnd 0.38fF
C26 X Gnd 0.32fF
C27 vdd Gnd 8.51fF
.ends dff

.subckt loadinv x vdd gnd
MN o x gnd gnd CMOSN W=0.9u L=0.18u
MP o x vdd vdd CMOSP W=1.8u L=0.18u
.ends loadinv
