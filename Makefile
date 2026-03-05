MPICXX := mpic++
STDCII := -std=c++23
MPIRUN := mpirun

#This this the number of processes used for each program, change if necessary or if you'd like.
NP := 4

P1_SRC := Problems/Problem1.cpp
P2_SRC := Problems/Problem2.cpp
P3_SRC := Problems/Problem3.cpp
P4_SRC := Problems/Problem4.cpp
P5_SRC := Problems/Problem5.cpp
P6_SRC := Problems/Problem6.cpp

P1_EXE := problem1
P2_EXE := problem2
P3_EXE := problem3
P4_EXE := problem4
P5_EXE := problem5
P6_EXE := problem6

.PHONY: all problem1 problem2 problem3 problem4 problem5 problem6 run1 run2 run3 run4 run5 run6 clean

all: problem1 problem2 problem3 problem4 problem5 problem6

problem1: $(P1_SRC)
	$(MPICXX) $(STDCII) -o $(P1_EXE) $(P1_SRC)

problem2: $(P2_SRC)
	$(MPICXX) $(STDCII) -o $(P2_EXE) $(P2_SRC)

problem3: $(P3_SRC)
	$(MPICXX) $(STDCII) -o $(P3_EXE) $(P3_SRC)

problem4: $(P4_SRC)
	$(MPICXX) $(STDCII) -o $(P4_EXE) $(P4_SRC)

problem5: $(P5_SRC)
	$(MPICXX) $(STDCII) -o $(P5_EXE) $(P5_SRC)

problem6: $(P6_SRC)
	$(MPICXX) $(STDCII) -o $(P6_EXE) $(P6_SRC)

run1: problem1
	$(MPIRUN) -np $(NP) ./$(P1_EXE)

run2: problem2
	$(MPIRUN) -np $(NP) ./$(P2_EXE)

run3: problem3
	$(MPIRUN) -np $(NP) ./$(P3_EXE)

run4: problem4
	$(MPIRUN) -np $(NP) ./$(P4_EXE)

run5: problem5
	$(MPIRUN) -np $(NP) ./$(P5_EXE)

run6: problem6
	$(MPIRUN) -np $(NP) ./$(P6_EXE)

clean:
	rm -f $(P1_EXE) $(P2_EXE) $(P3_EXE) $(P4_EXE) $(P5_EXE) $(P6_EXE)

# The following commands work as is,
# make (builds all),
# make problem1 ... make problem6,
# make run1 ... make run6,
# make clean
