#include <stdio.h>

typedef enum{
    ADD, SUBTRACT, MULTIPLY, DIVIDE
    // hey, ARM can't even do something my CPU can ;)
}Operation;

typedef struct{
    int MainRegister;
} CU;

typedef struct{
    int MainRegister;
} MAR;

typedef struct{
    int MainRegister;
} PC;

typedef struct{
    int Operation;
    int Value1;
    int Value2;
} MDR;

typedef struct{
    int MainRegister;
} ACC;

typedef struct{
    // 3KiB of mem? this isn't how it should work IRL, right?
    int HighMem[256]; // no, this isn't himem lol, this would store the operation, then midmem having the first val, lowmem having the second one
    int MidMem[256];
    int LowMem[256];
} Mem;

int OperationAdd(int Num1, int Num2){
    return Num1 + Num2;
}

int OperationSubtract(int Num1, int Num2){
    return Num1 - Num2;
}

int OperationTimes(int Num1, int Num2){
    return Num1 * Num2;
}

int OperationDivide(int Num1, int Num2){
    return Num1 / Num2;
}

int DoOperation(int Num1, int Num2, int Operation){
    if(Operation == 0){
        return OperationAdd(Num1, Num2);
    }

    if(Operation == 1){
        return OperationSubtract(Num1, Num2);
    }

    if(Operation == 2){
        return OperationTimes(Num1, Num2);
    }

    if(Operation == 3){
        return OperationDivide(Num1, Num2);
    }

    return -11;
};

int OneFdeCycle(PC *PC, MDR* MDR, MAR* MAR, CU* CU, Mem* Mem, ACC* ACC){
    CU->MainRegister = PC->MainRegister;
    PC->MainRegister++;
    MAR->MainRegister = CU->MainRegister;
    MDR->Operation = Mem->HighMem[MAR->MainRegister];
    MDR->Value1 = Mem->MidMem[MAR->MainRegister];
    MDR->Value2 = Mem->LowMem[MAR->MainRegister];
    ACC->MainRegister = DoOperation(MDR->Value1, MDR->Value2, MDR->Operation);
}

int main(){
    CU ControlUnit = {0};
    MAR MemAddRegister = {0};
    MDR MemDataRegister = {0};
    PC ProgramCounter = {0};
    ACC Accumulator = {0};
    Mem MainMemory = {0}; // set everything to 0

    ProgramCounter.MainRegister = 0; // program counter set to 1.

    // just quick test
    MainMemory.HighMem[0] = 3;
    MainMemory.MidMem[0] = 60;
    MainMemory.LowMem[0] = 10;

    OneFdeCycle(&ProgramCounter, &MemDataRegister, &MemAddRegister, &ControlUnit, &MainMemory, &Accumulator);

    if(Accumulator.MainRegister == -11){
        printf("disaster\n");
        return 1;
    }

    printf("%d\n", Accumulator.MainRegister);
}
