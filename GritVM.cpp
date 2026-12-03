#include "GritVM.hpp"

#include <fstream>
#include <iostream>

// Constructor
GritVM::GritVM() {
    reset();
}

// Load a GVM program from file and initialize data memory
STATUS GritVM::load(const std::string filename, const std::vector<long> &initialMemory) {
    if (machineStatus != WAITING) {
        return machineStatus;   // Only allow loading when machine is in WAITING state
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open file");   // Throw if file can't be opened 
    }

    instructMem.clear();
    dataMem.clear();
    accumulator = 0;

    // Copy initial memory into dataMem
    for (size_t i = 0; i < initialMemory.size(); i++) {
        dataMem.push_back(initialMemory[i]);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') 
            continue;    // Skip blank lines and comments

        Instruction instr = GVMHelper::parseInstruction(line);

        if (instr.operation == UNKNOWN_INSTRUCTION) {
            machineStatus = ERRORED;
            return machineStatus;   // Fail if an unknown instruction is found
        }
        instructMem.push_back(instr);   // add valid instruction to memory
    }

    // Set status based on whether any instructions were loaded or not
    if (instructMem.empty()) {
        machineStatus = WAITING;
    } else {
        machineStatus = READY;
        currentInstruct = instructMem.begin();  // start at the first instruction
    }
    return machineStatus;
}

// Run the loaded program until halted or errors appear
STATUS GritVM::run() {
    if (machineStatus != READY) {
        return machineStatus;   // only run if machine is READY
    }

    machineStatus = RUNNING;

    while (machineStatus == RUNNING) {
        if (currentInstruct.current == nullptr) {
            machineStatus = HALTED;     // stop if there's no more instructions
            break;
        }

        // Process the current instruction and calculate how far to jump
        long jump = evaluate(currentInstruct.current->instr);

        if (machineStatus != RUNNING) {
            break;      // Exit if an error or halt occurrs
        }

        advance(jump); // jump to the corresponding instruction
    }

    if (machineStatus == RUNNING) {
        machineStatus = HALTED;     // If we get to the end of program, set to HALTED
    }

    return machineStatus;
}

// Return a copy of data memory
std::vector<long> GritVM::getDataMem() {
    return dataMem.toStdVector();
}

// Reset GritVM
STATUS GritVM::reset() {
    dataMem.clear();
    instructMem.clear();
    accumulator = 0;
    machineStatus = WAITING;

    return machineStatus;
}


// Execute a single instruction and return how far to jump
long GritVM::evaluate(const Instruction& instr) {
    long arg = instr.argument;
    long size = static_cast<long>(dataMem.size());

    switch (instr.operation) {
        case CLEAR: 
            accumulator = 0;
            return 1;
            
        case AT: 
            accumulator = dataMem.get(arg); 
            return 1;

        case SET: 
            dataMem.set(arg, accumulator); 
            return 1;

        case INSERT: 
            dataMem.insert(arg, accumulator); 
            return 1;

        case ERASE: 
            dataMem.erase(arg); 
            return 1;

        case ADDCONST: 
            accumulator += arg; 
            return 1;

        case SUBCONST: 
            accumulator -= arg; 
            return 1;

        case MULCONST: 
            accumulator *= arg; 
            return 1;

        case DIVCONST: 
            if (arg == 0){ 
                machineStatus = ERRORED;    // division by zero error 
                return 0; 
            } 
            accumulator /= arg; 
            return 1;

        case ADDMEM: 
            accumulator += dataMem.get(arg); 
            return 1;

        case SUBMEM: 
            accumulator -= dataMem.get(arg); 
            return 1;

        case MULMEM: 
            accumulator *= dataMem.get(arg); 
            return 1;

        case DIVMEM: 
            if (dataMem.get(arg) == 0){ 
                machineStatus = ERRORED;    // division by zero error
                return 0; 
            } 
            accumulator /= dataMem.get(arg); 
            return 1;

        case JUMPREL: 
            return arg;

        case JUMPZERO: 
            return (accumulator == 0) ? arg : 1;

        case JUMPNZERO: 
            return (accumulator != 0) ? arg : 1;

        case NOOP: 
            return 1;

        case HALT: 
            machineStatus = HALTED; 
            return 0;

        case OUTPUT: 
            std::cout << accumulator << std::endl; 
            return 1;

        case CHECKMEM: 
            if (size < arg){ 
                machineStatus = ERRORED;    // Memory check failed
                return 0; }

            return 1;

        // Unknown instruction
        default: machineStatus = ERRORED;   
            return 0;
    }
}

// Move the current instruction pointer (forward or backward)
void GritVM::advance(long step) {
    if (step == 0) {
        machineStatus = ERRORED;     // Invalid zero step
        return;
    }

    // Move forward for positive steps
    while (step > 0) {
        if (currentInstruct.current == nullptr || currentInstruct.current->next == nullptr) {
            machineStatus = HALTED;
            return;
        }
        currentInstruct.current = currentInstruct.current->next;
        step--;
    }

    // Move backward for negative steps
    while (step < 0) {
        if (currentInstruct.current == nullptr || currentInstruct.current->prev == nullptr) {
            machineStatus = ERRORED;
            return;
        }
        currentInstruct.current = currentInstruct.current->prev;
        step++;
    }
}