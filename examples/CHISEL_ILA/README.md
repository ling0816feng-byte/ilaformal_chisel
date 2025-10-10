# Chisel FIFO ILA Verification

A comprehensive bounded model checking (BMC) verification framework for Chisel-generated FIFO designs using Instruction-Level Abstraction (ILA) models.

## Overview

This project demonstrates how to:
1. **Design FIFOs in Chisel**: Create hardware designs using Chisel HDL
2. **Generate RTL**: Convert Chisel to Verilog using the Chisel compiler  
3. **Model with ILA**: Create formal models using Instruction-Level Abstraction
4. **Verify with BMC**: Use bounded model checking to verify properties
5. **Compare Designs**: Analyze protected vs unprotected FIFO implementations

## Project Structure

```
CHISEL_ILA/
├── chisel/                          # Chisel HDL sources
│   ├── ChiselFifo.scala            # Main FIFO implementations
│   ├── build.sbt                   # Scala build configuration
│   ├── generate_verilog.sh         # Verilog generation script
│   ├── project/plugins.sbt         # SBT plugins
│   └── generated/                   # Generated Verilog files (after build)
├── src/                             # C++ ILA verification sources
│   ├── main.cc                     # Main verification program
│   ├── chisel_ila_fifo.h          # ILA model definitions
│   └── chisel_util.h               # BMC utility functions
├── cmake/                           # CMake configuration files
│   └── FindZ3.cmake                # Z3 library detection
├── build/                           # Build directory
├── CMakeLists.txt                   # CMake build configuration
└── README.md                        # This documentation
```

## FIFO Designs

### 1. ChiselFifoNoProtect
- **Purpose**: Demonstrates overflow/underflow vulnerabilities
- **Behavior**: Always executes read/write operations when enabled
- **Expected**: BMC should find overflow/underflow counterexamples
- **Key Features**:
  - No bounds checking
  - Minimal state (pointers + storage)
  - Matches original ILA BMC example structure

### 2. ChiselFifo (Protected)
- **Purpose**: Safe FIFO with overflow/underflow protection
- **Behavior**: Checks full/empty conditions before operations
- **Expected**: BMC should verify no overflow/underflow possible
- **Key Features**:
  - Explicit element counter
  - Full/empty flag generation
  - Safe operation conditions

### 3. PointerBasedFifo
- **Purpose**: Alternative protection using pointer arithmetic
- **Behavior**: Uses pointer comparison for full/empty detection
- **Expected**: BMC should verify safety properties
- **Key Features**:
  - No explicit counter
  - Pointer-based status detection
  - Circular buffer logic

## Configuration

All designs use consistent parameters:

```scala
// Chisel Configuration
dataWidth = 8      // 8-bit data elements
fifoDepth = 16     // 16-element capacity
```

```cpp
// ILA Configuration  
#define DATA_WIDTH 8      // Must match Chisel dataWidth
#define FIFO_SIZE 16      // Must match Chisel fifoDepth
#define FIFO_IDX_WIDTH 4  // log2(fifoDepth) = 4 bits
```

## Dependencies

### Required Software
1. **ILAng**: Instruction-Level Abstraction framework
2. **Z3**: Microsoft Z3 theorem prover
3. **CMake**: Build system (version ≥ 3.12)
4. **GCC/Clang**: C++17 compatible compiler

### Optional (for Chisel development)
1. **Scala**: Scala programming language
2. **SBT**: Scala Build Tool
3. **Java**: Java runtime for Scala/SBT

## Building the Project

### Quick Start
```bash
# Clone and enter the project directory
cd examples/CHISEL_ILA

# Create build directory
mkdir -p build && cd build

# Configure and build
cmake ..
make

# Run verification
./chisel_fifo_bmc 20
```

### Detailed Build Process

#### 1. Generate Verilog (Optional)
```bash
# Enter Chisel directory
cd chisel

# Make generation script executable
chmod +x generate_verilog.sh

# Generate Verilog files
./generate_verilog.sh

# Generated files will appear in:
# - chisel/generated/ChiselFifo.v
# - chisel/generated/ChiselFifoNoProtect.v
```

#### 2. Build ILA Verification
```bash
# Return to main directory
cd ..

# Configure build system
cmake -S . -B build

# Compile verification program
cmake --build build

# Alternative: use make targets
cd build
make                  # Build executable
make verify           # Build and run with bound=20
make verify_extensive # Build and run with bound=50
```

## Running Verification

### Basic Usage
```bash
./build/chisel_fifo_bmc <bound>
```

Where `<bound>` is the maximum number of verification steps.

### Examples
```bash
# Quick verification (recommended for testing)
./build/chisel_fifo_bmc 10

# Standard verification 
./build/chisel_fifo_bmc 20

# Extensive verification (may take longer)
./build/chisel_fifo_bmc 50
```

### Expected Output
```
╔═══════════════════════════════════════════════╗
║           CHISEL FIFO BMC VERIFICATION       ║
╠═══════════════════════════════════════════════╣
║  Configuration:                               ║
║    Data Width: 8 bits                         ║
║    FIFO Depth: 16 elements                    ║
║    BMC Bound:  20 steps                       ║
╚═══════════════════════════════════════════════╝

🔍 VERIFYING: ChiselFifoNoProtect
Check failed: ChiselFifoNoProtect can overflow at step 17
Check failed: ChiselFifoNoProtect can underflow at step 1

🔍 VERIFYING: ChiselFifo
ChiselFifo will not under/overflow
✅ Excellent: Protected FIFO prevents overflow/underflow conditions

🔍 VERIFYING: PointerBasedFifo  
PointerBasedFifo will not under/overflow
✅ Great: Pointer-based protection is effective

╔═══════════════════════════════════════════════╗
║              VERIFICATION SUMMARY            ║
║  ChiselFifoNoProtect: ✗ FAIL                 ║
║  ChiselFifo:          ✓ PASS                 ║
║  PointerBasedFifo:    ✓ PASS                 ║
║  Overall Result: ✗ SOME TESTS FAILED         ║
╚═══════════════════════════════════════════════╝
```

## Understanding Results

### Success Cases (Protected FIFOs)
- **PASS result**: No overflow/underflow found within bound
- **Interpretation**: Protection mechanisms are effective
- **Files**: No trace files generated (no counterexamples)

### Failure Cases (Unprotected FIFO)
- **FAIL result**: Overflow/underflow counterexamples found  
- **Interpretation**: Design vulnerabilities confirmed
- **Files**: Trace files contain counterexample execution paths
  - `chisel_overflow.trace`: Overflow counterexample
  - `chisel_underflow.trace`: Underflow counterexample

### Trace File Analysis
Trace files contain Z3 model assignments showing:
- Input values that trigger the violation
- State progression leading to overflow/underflow
- Exact step where violation occurs

## ILA Model Details

### State Variables
```cpp
// Common to all models
auto rptr    = m.NewBvState("rptr", FIFO_IDX_WIDTH + 1);  // Read pointer
auto wptr    = m.NewBvState("wptr", FIFO_IDX_WIDTH + 1);  // Write pointer  
auto storage = m.NewMemState("storage", FIFO_IDX_WIDTH, DATA_WIDTH); // Memory

// Protected models only
auto count   = m.NewBvState("count", FIFO_IDX_WIDTH + 1); // Element count
```

### Instructions

#### Enqueue (Unprotected)
```cpp
instr.SetDecode(w_en_in);  // Always execute when enabled
instr.SetUpdate(storage, Store(storage, wptr(FIFO_IDX_WIDTH-1,0), w_data_in));
instr.SetUpdate(wptr, wptr + 1);
```

#### Enqueue (Protected)  
```cpp
instr.SetDecode(w_en_in & (count < FIFO_SIZE));  // Check not full
instr.SetUpdate(storage, Store(storage, wptr(FIFO_IDX_WIDTH-1,0), w_data_in));
instr.SetUpdate(wptr, wptr + 1);
instr.SetUpdate(count, count + 1);  // Update counter
```

### Verification Properties

#### Overflow Property
```
G ¬(full ∧ wptr = c ∧ X(wptr = c + 1))
```
"Never write when FIFO is full"

#### Underflow Property  
```
G ¬(empty ∧ rptr = c ∧ X(rptr = c + 1))
```
"Never read when FIFO is empty"

## Chisel Implementation Highlights

### Key Chisel Features Demonstrated

#### 1. Parameterized Modules
```scala
class ChiselFifo(val dataWidth: Int = 8, val fifoDepth: Int = 16) extends Module
```

#### 2. Bundle I/O Interfaces
```scala
val io = IO(new Bundle {
  val w_en_in    = Input(Bool())
  val r_en_in    = Input(Bool())  
  val w_data_in  = Input(UInt(dataWidth.W))
  val r_data_out = Output(UInt(dataWidth.W))
})
```

#### 3. Registered State
```scala
val wptr  = RegInit(0.U(ptrWidth.W))
val rptr  = RegInit(0.U(ptrWidth.W))
val count = RegInit(0.U(ptrWidth.W))
```

#### 4. Conditional Updates
```scala
when(io.w_en_in && !fifo_full) {
  storage(wptr(addrWidth-1, 0)) := io.w_data_in
  wptr := wptr + 1.U
  count := count + 1.U
}
```

## Extending the Verification

### Adding New Properties
1. **Data Integrity**: Verify that data read equals data written
2. **Ordering**: Verify FIFO ordering properties  
3. **Reset Behavior**: Verify proper initialization
4. **Performance**: Verify throughput properties

### Custom BMC Functions
```cpp
bool VerifyDataIntegrity(Ila fifo, int steps) {
  // Check that data_out matches expected data
  // based on FIFO ordering semantics
}

bool VerifyResetBehavior(Ila fifo) {
  // Verify that reset brings FIFO to initial state
}
```

## Troubleshooting

### Common Build Issues

#### ILAng Not Found
```bash
# Install ILAng or set environment variables
export ILANG_ROOT=/path/to/ilang
export PKG_CONFIG_PATH=$ILANG_ROOT/lib/pkgconfig:$PKG_CONFIG_PATH
```

#### Z3 Not Found
```bash
# Install Z3 or set environment variables  
export Z3_ROOT=/path/to/z3
```

#### Compilation Errors
```bash
# Ensure C++17 support
gcc --version  # Should be ≥ 7.0
clang --version  # Should be ≥ 5.0
```

### Runtime Issues

#### Verification Too Slow
- Reduce BMC bound
- Use Release build: `cmake -DCMAKE_BUILD_TYPE=Release ..`
- Check available memory

#### No Counterexamples Found
- Increase BMC bound
- Verify ILA model correctness
- Check property definitions

### Chisel Issues

#### Verilog Generation Fails
```bash
# Check Scala/SBT installation
scala -version
sbt --version

# Update dependencies in build.sbt
```

## Performance Notes

### BMC Complexity
- **Time Complexity**: Exponential in bound depth
- **Memory Usage**: Proportional to bound × state size
- **Recommended Bounds**:
  - Testing: 10-20 steps
  - Verification: 20-50 steps
  - Deep analysis: 50-100 steps

### Optimization Tips
1. **Use Release builds** for production verification
2. **Start with small bounds** to validate setup
3. **Run overnight** for extensive verification
4. **Parallelize** different property checks

## Related Work

This project builds upon:
- **Original FIFO-BMC example**: Basic ILA BMC verification
- **Chisel framework**: Modern hardware description language
- **ILAng**: Instruction-level abstraction for hardware
- **Z3 theorem prover**: SMT solving for formal verification

## Contributing

To extend this project:
1. **Add new FIFO variants** in `chisel/ChiselFifo.scala`
2. **Create corresponding ILA models** in `src/chisel_ila_fifo.h`  
3. **Implement verification functions** in `src/chisel_util.h`
4. **Update main program** in `src/main.cc`
5. **Document changes** in this README

## License

This project is part of the IMDb-Archive repository and follows the same licensing terms.

## Acknowledgments

- **ILAng development team** for the verification framework
- **Chisel development team** for the hardware design language  
- **Z3 development team** for the theorem prover
- **Original FIFO-BMC example** for the verification methodology