/************************************************************************************************************/
/*   Program Name: GritVM Implementation                                                                    */
/*                                                                                                          */
/*   Program Description: This program implements a GritVM interpreter capable of loading,                  */
/*                        running, and managing programs written in the GritVM Assembly Language.           */
/*                        It uses a doubly linked list to store instructions and a custom vector to store   */
/*                        data memory. The machine processes commands such as mathematical operations,      */
/*                        memory management, jumps, and output functions.                                   */
/*                                                                                                          */
/*   Authors: Ethan Hayes   (freyestorres@usf.edu)                                                          */
/*            Nurdaulet Berkutov    (Berkutov@usf.edu)                                                      */
/*                                                                                                          */
/************************************************************************************************************/

#ifndef GRITVM_H
#define GRITVM_H

#include "GritVMBase.hpp"
#include "MyVector.hpp"
#include "MyList.hpp"
#include <string>

// GritVM class
class GritVM : public GritVMInterface {
private:
    MyVector dataMem;                   // Custom vector to store data memory
    MyList instructMem;                 // Custom doubly linked list to store instruction memory
    MyList::Iterator currentInstruct;   // Iterator to track the 'current' instruction

    STATUS machineStatus;
    long accumulator;

    long evaluate(const Instruction &instr);
    void advance(long offset);

public:
    GritVM();   // Constructor

    // Load program from file
    STATUS load(const std::string filename, const std::vector<long>& initialMemory);

    // Execute loaded program
    STATUS run();

    // Reset GritVM
    STATUS reset();

    // Return a copy of the current data memory
    std::vector<long> getDataMem();
};

#endif
