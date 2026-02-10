.name "DZT"
.comment ""

start:
	live    %1
	ld    %16777216, r2
	ld    %190316544, r3
	ld    %24, r7
	ld    %19, r8
	fork    %:second

first:
	    fork    %:third
	    ld    %29, r10
	    ld    %25, r11
	    ld    %50987008, r9
	    and    r16, r16, r16
	    zjmp    %:fifth

second:
	    fork    %:fourth
	    ld    %35, r10
	    ld    %31, r11
	    ld    %151715840, r9
	    and    r16, r16, r16
	    zjmp    %:fifth

third:
	    ld    %34013184, r9
	    ld    %17, r10
	    ld    %13, r11
	    and    r16, r16, r16
	    zjmp    %:fifth

fourth:
	    ld    %17301504, r9
	    ld    %23, r10
	    ld    %19, r11
	    and    r16, r16, r16
	    zjmp    %:fifth

fifth:
	    sti    r2, r7, %0
	    sti    r1, r8, %0
	    sti    r3, r10, %0
	    sti    r9, r11, %0
