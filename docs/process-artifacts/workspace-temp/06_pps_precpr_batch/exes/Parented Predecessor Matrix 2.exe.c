typedef unsigned char   undefined;

typedef unsigned char    bool;
typedef unsigned char    byte;
typedef unsigned int    dword;
float16
typedef pointer32 ImageBaseOffset32;

typedef long long    int16;
typedef long long    longlong;
typedef unsigned long long    qword;
typedef unsigned char    uchar;
typedef unsigned int    uint;
typedef unsigned long long    uint16;
typedef unsigned long long    uintptr_t;
typedef unsigned long    ulong;
typedef unsigned long long    ulonglong;
typedef unsigned char    undefined1;
typedef unsigned short    undefined2;
typedef unsigned int    undefined4;
typedef unsigned long long    undefined8;
typedef unsigned short    ushort;
typedef short    wchar_t;
typedef unsigned short    word;
typedef struct pseudoRelocItemV2 pseudoRelocItemV2, *PpseudoRelocItemV2;

struct pseudoRelocItemV2 {
    ImageBaseOffset32 sym;
    dword target;
    dword flags;
};

typedef struct pseudoRelocListHeader pseudoRelocListHeader, *PpseudoRelocListHeader;

struct pseudoRelocListHeader {
    dword zero1;
    dword zero2;
    dword version;
};

typedef struct _STARTUPINFOA _STARTUPINFOA, *P_STARTUPINFOA;

typedef ulong DWORD;

typedef char CHAR;

typedef CHAR *LPSTR;

typedef ushort WORD;

typedef uchar BYTE;

typedef BYTE *LPBYTE;

typedef void *HANDLE;

struct _STARTUPINFOA {
    DWORD cb;
    LPSTR lpReserved;
    LPSTR lpDesktop;
    LPSTR lpTitle;
    DWORD dwX;
    DWORD dwY;
    DWORD dwXSize;
    DWORD dwYSize;
    DWORD dwXCountChars;
    DWORD dwYCountChars;
    DWORD dwFillAttribute;
    DWORD dwFlags;
    WORD wShowWindow;
    WORD cbReserved2;
    LPBYTE lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
};

typedef struct _STARTUPINFOA *LPSTARTUPINFOA;

typedef struct _RTL_CRITICAL_SECTION _RTL_CRITICAL_SECTION, *P_RTL_CRITICAL_SECTION;

typedef struct _RTL_CRITICAL_SECTION *PRTL_CRITICAL_SECTION;

typedef PRTL_CRITICAL_SECTION LPCRITICAL_SECTION;

typedef struct _RTL_CRITICAL_SECTION_DEBUG _RTL_CRITICAL_SECTION_DEBUG, *P_RTL_CRITICAL_SECTION_DEBUG;

typedef struct _RTL_CRITICAL_SECTION_DEBUG *PRTL_CRITICAL_SECTION_DEBUG;

typedef long LONG;

typedef ulonglong ULONG_PTR;

typedef struct _LIST_ENTRY _LIST_ENTRY, *P_LIST_ENTRY;

typedef struct _LIST_ENTRY LIST_ENTRY;

struct _RTL_CRITICAL_SECTION {
    PRTL_CRITICAL_SECTION_DEBUG DebugInfo;
    LONG LockCount;
    LONG RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    ULONG_PTR SpinCount;
};

struct _RTL_CRITICAL_SECTION_DEBUG {
    WORD Type;
    WORD CreatorBackTraceIndex;
    struct _RTL_CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    DWORD EntryCount;
    DWORD ContentionCount;
    DWORD Flags;
    WORD CreatorBackTraceIndexHigh;
    WORD SpareWORD;
};

struct _LIST_ENTRY {
    struct _LIST_ENTRY *Flink;
    struct _LIST_ENTRY *Blink;
};

typedef struct _EXCEPTION_POINTERS _EXCEPTION_POINTERS, *P_EXCEPTION_POINTERS;

typedef LONG (*PTOP_LEVEL_EXCEPTION_FILTER)(struct _EXCEPTION_POINTERS *);

typedef struct _EXCEPTION_RECORD _EXCEPTION_RECORD, *P_EXCEPTION_RECORD;

typedef struct _EXCEPTION_RECORD EXCEPTION_RECORD;

typedef EXCEPTION_RECORD *PEXCEPTION_RECORD;

typedef struct _CONTEXT _CONTEXT, *P_CONTEXT;

typedef struct _CONTEXT *PCONTEXT;

typedef void *PVOID;

typedef ulonglong DWORD64;

typedef union _union_54 _union_54, *P_union_54;

typedef struct _M128A _M128A, *P_M128A;

typedef struct _M128A M128A;

typedef struct _XSAVE_FORMAT _XSAVE_FORMAT, *P_XSAVE_FORMAT;

typedef struct _XSAVE_FORMAT XSAVE_FORMAT;

typedef XSAVE_FORMAT XMM_SAVE_AREA32;

typedef struct _struct_55 _struct_55, *P_struct_55;

typedef ulonglong ULONGLONG;

typedef longlong LONGLONG;

struct _EXCEPTION_POINTERS {
    PEXCEPTION_RECORD ExceptionRecord;
    PCONTEXT ContextRecord;
};

struct _EXCEPTION_RECORD {
    DWORD ExceptionCode;
    DWORD ExceptionFlags;
    struct _EXCEPTION_RECORD *ExceptionRecord;
    PVOID ExceptionAddress;
    DWORD NumberParameters;
    ULONG_PTR ExceptionInformation[15];
};

struct _struct_55 {
    M128A Header[2];
    M128A Legacy[8];
    M128A Xmm0;
    M128A Xmm1;
    M128A Xmm2;
    M128A Xmm3;
    M128A Xmm4;
    M128A Xmm5;
    M128A Xmm6;
    M128A Xmm7;
    M128A Xmm8;
    M128A Xmm9;
    M128A Xmm10;
    M128A Xmm11;
    M128A Xmm12;
    M128A Xmm13;
    M128A Xmm14;
    M128A Xmm15;
};

struct _M128A {
    ULONGLONG Low;
    LONGLONG High;
};

struct _XSAVE_FORMAT {
    WORD ControlWord;
    WORD StatusWord;
    BYTE TagWord;
    BYTE Reserved1;
    WORD ErrorOpcode;
    DWORD ErrorOffset;
    WORD ErrorSelector;
    WORD Reserved2;
    DWORD DataOffset;
    WORD DataSelector;
    WORD Reserved3;
    DWORD MxCsr;
    DWORD MxCsr_Mask;
    M128A FloatRegisters[8];
    M128A XmmRegisters[16];
    BYTE Reserved4[96];
};

union _union_54 {
    XMM_SAVE_AREA32 FltSave;
    struct _struct_55 s;
};

struct _CONTEXT {
    DWORD64 P1Home;
    DWORD64 P2Home;
    DWORD64 P3Home;
    DWORD64 P4Home;
    DWORD64 P5Home;
    DWORD64 P6Home;
    DWORD ContextFlags;
    DWORD MxCsr;
    WORD SegCs;
    WORD SegDs;
    WORD SegEs;
    WORD SegFs;
    WORD SegGs;
    WORD SegSs;
    DWORD EFlags;
    DWORD64 Dr0;
    DWORD64 Dr1;
    DWORD64 Dr2;
    DWORD64 Dr3;
    DWORD64 Dr6;
    DWORD64 Dr7;
    DWORD64 Rax;
    DWORD64 Rcx;
    DWORD64 Rdx;
    DWORD64 Rbx;
    DWORD64 Rsp;
    DWORD64 Rbp;
    DWORD64 Rsi;
    DWORD64 Rdi;
    DWORD64 R8;
    DWORD64 R9;
    DWORD64 R10;
    DWORD64 R11;
    DWORD64 R12;
    DWORD64 R13;
    DWORD64 R14;
    DWORD64 R15;
    DWORD64 Rip;
    union _union_54 u;
    M128A VectorRegister[26];
    DWORD64 VectorControl;
    DWORD64 DebugControl;
    DWORD64 LastBranchToRip;
    DWORD64 LastBranchFromRip;
    DWORD64 LastExceptionToRip;
    DWORD64 LastExceptionFromRip;
};

typedef PTOP_LEVEL_EXCEPTION_FILTER LPTOP_LEVEL_EXCEPTION_FILTER;

typedef struct _DISPATCHER_CONTEXT _DISPATCHER_CONTEXT, *P_DISPATCHER_CONTEXT;

struct _DISPATCHER_CONTEXT {
};

typedef enum _EXCEPTION_DISPOSITION {
    ExceptionContinueExecution=0,
    ExceptionContinueSearch=1,
    ExceptionNestedException=2,
    ExceptionCollidedUnwind=3
} _EXCEPTION_DISPOSITION;

typedef enum _EXCEPTION_DISPOSITION EXCEPTION_DISPOSITION;

typedef struct _exception _exception, *P_exception;

struct _exception {
    int type;
    char *name;
    double arg1;
    double arg2;
    double retval;
};

typedef struct _iobuf _iobuf, *P_iobuf;

struct _iobuf {
    char *_ptr;
    int _cnt;
    char *_base;
    int _flag;
    int _file;
    int _charbuf;
    int _bufsiz;
    char *_tmpfname;
};

typedef struct _iobuf FILE;

typedef char *va_list;


// WARNING! conflicting data type names: /vadefs.h/uintptr_t - /uintptr_t

typedef ulonglong size_t;

typedef uchar UQItype;

typedef undefined complex long double[32];

typedef qword complex float;

typedef undefined complex double[16];

typedef float16 _Float128;

typedef uint hashval_t;

typedef int16 __int128;

typedef undefined complex _Float128[32];

typedef hashval_t (*htab_hash)(void *);

typedef int (*htab_eq)(void *, void *);

typedef enum stringop_alg {
    no_stringop=0,
    libcall=1,
    rep_prefix_1_byte=2,
    rep_prefix_4_byte=3,
    rep_prefix_8_byte=4,
    loop_1_byte=5,
    loop=6,
    unrolled_loop=7,
    vector_loop=8,
    last_alg=9
} stringop_alg;

typedef enum processor_type {
    PROCESSOR_GENERIC=0,
    PROCESSOR_I386=1,
    PROCESSOR_I486=2,
    PROCESSOR_PENTIUM=3,
    PROCESSOR_LAKEMONT=4,
    PROCESSOR_PENTIUMPRO=5,
    PROCESSOR_PENTIUM4=6,
    PROCESSOR_NOCONA=7,
    PROCESSOR_CORE2=8,
    PROCESSOR_NEHALEM=9,
    PROCESSOR_SANDYBRIDGE=10,
    PROCESSOR_HASWELL=11,
    PROCESSOR_BONNELL=12,
    PROCESSOR_SILVERMONT=13,
    PROCESSOR_KNL=14,
    PROCESSOR_KNM=15,
    PROCESSOR_SKYLAKE=16,
    PROCESSOR_SKYLAKE_AVX512=17,
    PROCESSOR_CANNONLAKE=18,
    PROCESSOR_ICELAKE_CLIENT=19,
    PROCESSOR_ICELAKE_SERVER=20,
    PROCESSOR_INTEL=21,
    PROCESSOR_GEODE=22,
    PROCESSOR_K6=23,
    PROCESSOR_ATHLON=24,
    PROCESSOR_K8=25,
    PROCESSOR_AMDFAM10=26,
    PROCESSOR_BDVER1=27,
    PROCESSOR_BDVER2=28,
    PROCESSOR_BDVER3=29,
    PROCESSOR_BDVER4=30,
    PROCESSOR_BTVER1=31,
    PROCESSOR_BTVER2=32,
    PROCESSOR_ZNVER1=33,
    PROCESSOR_max=34
} processor_type;

typedef enum ix86_arch_indices {
    X86_ARCH_CMOV=0,
    X86_ARCH_CMPXCHG=1,
    X86_ARCH_CMPXCHG8B=2,
    X86_ARCH_XADD=3,
    X86_ARCH_BSWAP=4,
    X86_ARCH_LAST=5
} ix86_arch_indices;

typedef struct stringop_algs stringop_algs, *Pstringop_algs;

typedef struct stringop_strategy stringop_strategy, *Pstringop_strategy;

struct stringop_algs {
    enum stringop_alg unknown_size;
    struct stringop_strategy size[4];
};

struct stringop_strategy {
    int max;
    enum stringop_alg alg;
    int noalign;
};

typedef struct processor_costs processor_costs, *Pprocessor_costs;

struct processor_costs {
    int add;
    int lea;
    int shift_var;
    int shift_const;
    int mult_init[5];
    int mult_bit;
    int divide[5];
    int movsx;
    int movzx;
    int large_insn;
    int move_ratio;
    int movzbl_load;
    int int_load[3];
    int int_store[3];
    int fp_move;
    int fp_load[3];
    int fp_store[3];
    int mmx_move;
    int mmx_load[2];
    int mmx_store[2];
    int xmm_move;
    int ymm_move;
    int zmm_move;
    int sse_load[5];
    int sse_unaligned_load[5];
    int sse_store[5];
    int sse_unaligned_store[5];
    int mmxsse_to_integer;
    int ssemmx_to_integer;
    int gather_static;
    int gather_per_elt;
    int scatter_static;
    int scatter_per_elt;
    int l1_cache_size;
    int l2_cache_size;
    int prefetch_block;
    int simultaneous_prefetches;
    int branch_cost;
    int fadd;
    int fmul;
    int fdiv;
    int fabs;
    int fchs;
    int fsqrt;
    int sse_op;
    int addss;
    int mulss;
    int mulsd;
    int fmass;
    int fmasd;
    int divss;
    int divsd;
    int sqrtss;
    int sqrtsd;
    int reassoc_int;
    int reassoc_fp;
    int reassoc_vec_int;
    int reassoc_vec_fp;
    struct stringop_algs *memcpy;
    struct stringop_algs *memset;
    int cond_taken_branch_cost;
    int cond_not_taken_branch_cost;
};

typedef enum reg_class {
    NO_REGS=0,
    AREG=1,
    DREG=2,
    CREG=3,
    BREG=4,
    SIREG=5,
    DIREG=6,
    AD_REGS=7,
    CLOBBERED_REGS=8,
    Q_REGS=9,
    NON_Q_REGS=10,
    TLS_GOTBASE_REGS=11,
    INDEX_REGS=12,
    LEGACY_REGS=13,
    GENERAL_REGS=14,
    FP_TOP_REG=15,
    FP_SECOND_REG=16,
    FLOAT_REGS=17,
    SSE_FIRST_REG=18,
    NO_REX_SSE_REGS=19,
    SSE_REGS=20,
    EVEX_SSE_REGS=21,
    BND_REGS=22,
    ALL_SSE_REGS=23,
    MMX_REGS=24,
    FP_TOP_SSE_REGS=25,
    FP_SECOND_SSE_REGS=26,
    FLOAT_SSE_REGS=27,
    FLOAT_INT_REGS=28,
    INT_SSE_REGS=29,
    FLOAT_INT_SSE_REGS=30,
    MASK_EVEX_REGS=31,
    MASK_REGS=32,
    MOD4_SSE_REGS=33,
    ALL_REGS=34,
    LIM_REG_CLASSES=35
} reg_class;

typedef enum ix86_tune_indices {
    X86_TUNE_SCHEDULE=0,
    X86_TUNE_PARTIAL_REG_DEPENDENCY=1,
    X86_TUNE_SSE_PARTIAL_REG_DEPENDENCY=2,
    X86_TUNE_SSE_SPLIT_REGS=3,
    X86_TUNE_PARTIAL_FLAG_REG_STALL=4,
    X86_TUNE_MOVX=5,
    X86_TUNE_MEMORY_MISMATCH_STALL=6,
    X86_TUNE_FUSE_CMP_AND_BRANCH_32=7,
    X86_TUNE_FUSE_CMP_AND_BRANCH_64=8,
    X86_TUNE_FUSE_CMP_AND_BRANCH_SOFLAGS=9,
    X86_TUNE_FUSE_ALU_AND_BRANCH=10,
    X86_TUNE_ACCUMULATE_OUTGOING_ARGS=11,
    X86_TUNE_PROLOGUE_USING_MOVE=12,
    X86_TUNE_EPILOGUE_USING_MOVE=13,
    X86_TUNE_USE_LEAVE=14,
    X86_TUNE_PUSH_MEMORY=15,
    X86_TUNE_SINGLE_PUSH=16,
    X86_TUNE_DOUBLE_PUSH=17,
    X86_TUNE_SINGLE_POP=18,
    X86_TUNE_DOUBLE_POP=19,
    X86_TUNE_PAD_SHORT_FUNCTION=20,
    X86_TUNE_PAD_RETURNS=21,
    X86_TUNE_FOUR_JUMP_LIMIT=22,
    X86_TUNE_SOFTWARE_PREFETCHING_BENEFICIAL=23,
    X86_TUNE_LCP_STALL=24,
    X86_TUNE_READ_MODIFY=25,
    X86_TUNE_USE_INCDEC=26,
    X86_TUNE_INTEGER_DFMODE_MOVES=27,
    X86_TUNE_OPT_AGU=28,
    X86_TUNE_AVOID_LEA_FOR_ADDR=29,
    X86_TUNE_SLOW_IMUL_IMM32_MEM=30,
    X86_TUNE_SLOW_IMUL_IMM8=31,
    X86_TUNE_AVOID_MEM_OPND_FOR_CMOVE=32,
    X86_TUNE_SINGLE_STRINGOP=33,
    X86_TUNE_MISALIGNED_MOVE_STRING_PRO_EPILOGUES=34,
    X86_TUNE_USE_SAHF=35,
    X86_TUNE_USE_CLTD=36,
    X86_TUNE_USE_BT=37,
    X86_TUNE_AVOID_FALSE_DEP_FOR_BMI=38,
    X86_TUNE_ADJUST_UNROLL=39,
    X86_TUNE_ONE_IF_CONV_INSN=40,
    X86_TUNE_USE_HIMODE_FIOP=41,
    X86_TUNE_USE_SIMODE_FIOP=42,
    X86_TUNE_USE_FFREEP=43,
    X86_TUNE_EXT_80387_CONSTANTS=44,
    X86_TUNE_GENERAL_REGS_SSE_SPILL=45,
    X86_TUNE_SSE_UNALIGNED_LOAD_OPTIMAL=46,
    X86_TUNE_SSE_UNALIGNED_STORE_OPTIMAL=47,
    X86_TUNE_SSE_PACKED_SINGLE_INSN_OPTIMAL=48,
    X86_TUNE_SSE_TYPELESS_STORES=49,
    X86_TUNE_SSE_LOAD0_BY_PXOR=50,
    X86_TUNE_INTER_UNIT_MOVES_TO_VEC=51,
    X86_TUNE_INTER_UNIT_MOVES_FROM_VEC=52,
    X86_TUNE_INTER_UNIT_CONVERSIONS=53,
    X86_TUNE_SPLIT_MEM_OPND_FOR_FP_CONVERTS=54,
    X86_TUNE_USE_VECTOR_FP_CONVERTS=55,
    X86_TUNE_USE_VECTOR_CONVERTS=56,
    X86_TUNE_SLOW_PSHUFB=57,
    X86_TUNE_AVOID_4BYTE_PREFIXES=58,
    X86_TUNE_USE_GATHER=59,
    X86_TUNE_AVOID_128FMA_CHAINS=60,
    X86_TUNE_AVX256_UNALIGNED_LOAD_OPTIMAL=61,
    X86_TUNE_AVX256_UNALIGNED_STORE_OPTIMAL=62,
    X86_TUNE_AVX128_OPTIMAL=63,
    X86_TUNE_AVX256_OPTIMAL=64,
    X86_TUNE_DOUBLE_WITH_ADD=65,
    X86_TUNE_ALWAYS_FANCY_MATH_387=66,
    X86_TUNE_UNROLL_STRLEN=67,
    X86_TUNE_SHIFT1=68,
    X86_TUNE_ZERO_EXTEND_WITH_AND=69,
    X86_TUNE_PROMOTE_HIMODE_IMUL=70,
    X86_TUNE_FAST_PREFIX=71,
    X86_TUNE_READ_MODIFY_WRITE=72,
    X86_TUNE_MOVE_M1_VIA_OR=73,
    X86_TUNE_NOT_UNPAIRABLE=74,
    X86_TUNE_PARTIAL_REG_STALL=75,
    X86_TUNE_PROMOTE_QIMODE=76,
    X86_TUNE_PROMOTE_HI_REGS=77,
    X86_TUNE_HIMODE_MATH=78,
    X86_TUNE_SPLIT_LONG_MOVES=79,
    X86_TUNE_USE_XCHGB=80,
    X86_TUNE_USE_MOV0=81,
    X86_TUNE_NOT_VECTORMODE=82,
    X86_TUNE_AVOID_VECTOR_DECODE=83,
    X86_TUNE_BRANCH_PREDICTION_HINTS=84,
    X86_TUNE_QIMODE_MATH=85,
    X86_TUNE_PROMOTE_QI_REGS=86,
    X86_TUNE_EMIT_VZEROUPPER=87,
    X86_TUNE_LAST=88
} ix86_tune_indices;

typedef void (*func_ptr)(void);

typedef union _dont_use_tree_here_ _dont_use_tree_here_, *P_dont_use_tree_here_;

union _dont_use_tree_here_ {
};

typedef struct _RUNTIME_FUNCTION _RUNTIME_FUNCTION, *P_RUNTIME_FUNCTION;

struct _RUNTIME_FUNCTION {
    DWORD BeginAddress;
    DWORD EndAddress;
    DWORD UnwindData;
};

typedef struct _IMAGE_SECTION_HEADER _IMAGE_SECTION_HEADER, *P_IMAGE_SECTION_HEADER;

typedef union _union_238 _union_238, *P_union_238;

union _union_238 {
    DWORD PhysicalAddress;
    DWORD VirtualSize;
};

struct _IMAGE_SECTION_HEADER {
    BYTE Name[8];
    union _union_238 Misc;
    DWORD VirtualAddress;
    DWORD SizeOfRawData;
    DWORD PointerToRawData;
    DWORD PointerToRelocations;
    DWORD PointerToLinenumbers;
    WORD NumberOfRelocations;
    WORD NumberOfLinenumbers;
    DWORD Characteristics;
};

typedef struct _RUNTIME_FUNCTION *PRUNTIME_FUNCTION;

typedef struct _UNWIND_HISTORY_TABLE_ENTRY _UNWIND_HISTORY_TABLE_ENTRY, *P_UNWIND_HISTORY_TABLE_ENTRY;

typedef struct _UNWIND_HISTORY_TABLE_ENTRY UNWIND_HISTORY_TABLE_ENTRY;

struct _UNWIND_HISTORY_TABLE_ENTRY {
    DWORD64 ImageBase;
    PRUNTIME_FUNCTION FunctionEntry;
};

typedef union _union_61 _union_61, *P_union_61;

typedef struct _M128A *PM128A;

typedef struct _struct_62 _struct_62, *P_struct_62;

struct _struct_62 {
    PM128A Xmm0;
    PM128A Xmm1;
    PM128A Xmm2;
    PM128A Xmm3;
    PM128A Xmm4;
    PM128A Xmm5;
    PM128A Xmm6;
    PM128A Xmm7;
    PM128A Xmm8;
    PM128A Xmm9;
    PM128A Xmm10;
    PM128A Xmm11;
    PM128A Xmm12;
    PM128A Xmm13;
    PM128A Xmm14;
    PM128A Xmm15;
};

union _union_61 {
    PM128A FloatingContext[16];
    struct _struct_62 s;
};

typedef union _union_63 _union_63, *P_union_63;

typedef ulonglong *PDWORD64;

typedef struct _struct_64 _struct_64, *P_struct_64;

struct _struct_64 {
    PDWORD64 Rax;
    PDWORD64 Rcx;
    PDWORD64 Rdx;
    PDWORD64 Rbx;
    PDWORD64 Rsp;
    PDWORD64 Rbp;
    PDWORD64 Rsi;
    PDWORD64 Rdi;
    PDWORD64 R8;
    PDWORD64 R9;
    PDWORD64 R10;
    PDWORD64 R11;
    PDWORD64 R12;
    PDWORD64 R13;
    PDWORD64 R14;
    PDWORD64 R15;
};

union _union_63 {
    PDWORD64 IntegerContext[16];
    struct _struct_64 s;
};

typedef EXCEPTION_DISPOSITION (EXCEPTION_ROUTINE)(struct _EXCEPTION_RECORD *, PVOID, struct _CONTEXT *, PVOID);

typedef struct _UNWIND_HISTORY_TABLE _UNWIND_HISTORY_TABLE, *P_UNWIND_HISTORY_TABLE;

struct _UNWIND_HISTORY_TABLE {
    DWORD Count;
    BYTE LocalHint;
    BYTE GlobalHint;
    BYTE Search;
    BYTE Once;
    DWORD64 LowAddress;
    DWORD64 HighAddress;
    UNWIND_HISTORY_TABLE_ENTRY Entry[12];
};

typedef struct _MEMORY_BASIC_INFORMATION _MEMORY_BASIC_INFORMATION, *P_MEMORY_BASIC_INFORMATION;

typedef struct _MEMORY_BASIC_INFORMATION *PMEMORY_BASIC_INFORMATION;

typedef ULONG_PTR SIZE_T;

struct _MEMORY_BASIC_INFORMATION {
    PVOID BaseAddress;
    PVOID AllocationBase;
    DWORD AllocationProtect;
    SIZE_T RegionSize;
    DWORD State;
    DWORD Protect;
    DWORD Type;
};

typedef struct _KNONVOLATILE_CONTEXT_POINTERS _KNONVOLATILE_CONTEXT_POINTERS, *P_KNONVOLATILE_CONTEXT_POINTERS;

union _union_61 {
    PM128A FloatingContext[16];
    struct _struct_62 s;
};

union _union_63 {
    PDWORD64 IntegerContext[16];
    struct _struct_64 s;
};

struct _KNONVOLATILE_CONTEXT_POINTERS {
    union _union_61 u;
    union _union_63 u2;
};

typedef union _LARGE_INTEGER _LARGE_INTEGER, *P_LARGE_INTEGER;

typedef struct _struct_19 _struct_19, *P_struct_19;

typedef struct _struct_20 _struct_20, *P_struct_20;

struct _struct_19 {
    DWORD LowPart;
    LONG HighPart;
};

struct _struct_20 {
    DWORD LowPart;
    LONG HighPart;
};

union _LARGE_INTEGER {
    struct _struct_19 s;
    struct _struct_20 u;
    LONGLONG QuadPart;
};

typedef union _LARGE_INTEGER LARGE_INTEGER;

typedef struct _IMAGE_SECTION_HEADER *PIMAGE_SECTION_HEADER;

typedef BYTE BOOLEAN;

typedef struct _UNWIND_HISTORY_TABLE *PUNWIND_HISTORY_TABLE;

typedef struct _KNONVOLATILE_CONTEXT_POINTERS *PKNONVOLATILE_CONTEXT_POINTERS;

typedef EXCEPTION_ROUTINE *PEXCEPTION_ROUTINE;

typedef struct IMAGE_DOS_HEADER IMAGE_DOS_HEADER, *PIMAGE_DOS_HEADER;

struct IMAGE_DOS_HEADER {
    char e_magic[2]; // Magic number
    word e_cblp; // Bytes of last page
    word e_cp; // Pages in file
    word e_crlc; // Relocations
    word e_cparhdr; // Size of header in paragraphs
    word e_minalloc; // Minimum extra paragraphs needed
    word e_maxalloc; // Maximum extra paragraphs needed
    word e_ss; // Initial (relative) SS value
    word e_sp; // Initial SP value
    word e_csum; // Checksum
    word e_ip; // Initial IP value
    word e_cs; // Initial (relative) CS value
    word e_lfarlc; // File address of relocation table
    word e_ovno; // Overlay number
    word e_res[4][4]; // Reserved words
    word e_oemid; // OEM identifier (for e_oeminfo)
    word e_oeminfo; // OEM information; e_oemid specific
    word e_res2[10][10]; // Reserved words
    dword e_lfanew; // File address of new exe header
    byte e_program[64]; // Actual DOS program
};

typedef ULONG_PTR DWORD_PTR;

typedef struct _FILETIME _FILETIME, *P_FILETIME;

typedef struct _FILETIME *LPFILETIME;

struct _FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

typedef DWORD *PDWORD;

typedef BYTE *PBYTE;

typedef void *LPCVOID;

typedef void *LPVOID;

typedef int BOOL;

typedef uint UINT;

typedef struct IMAGE_OPTIONAL_HEADER64 IMAGE_OPTIONAL_HEADER64, *PIMAGE_OPTIONAL_HEADER64;

typedef struct IMAGE_DATA_DIRECTORY IMAGE_DATA_DIRECTORY, *PIMAGE_DATA_DIRECTORY;

struct IMAGE_OPTIONAL_HEADER64 {
    word Magic;
    byte MajorLinkerVersion;
    byte MinorLinkerVersion;
    dword SizeOfCode;
    dword SizeOfInitializedData;
    dword SizeOfUninitializedData;
    ImageBaseOffset32 AddressOfEntryPoint;
    ImageBaseOffset32 BaseOfCode;
    pointer64 ImageBase;
    dword SectionAlignment;
    dword FileAlignment;
    word MajorOperatingSystemVersion;
    word MinorOperatingSystemVersion;
    word MajorImageVersion;
    word MinorImageVersion;
    word MajorSubsystemVersion;
    word MinorSubsystemVersion;
    dword Win32VersionValue;
    dword SizeOfImage;
    dword SizeOfHeaders;
    dword CheckSum;
    word Subsystem;
    word DllCharacteristics;
    qword SizeOfStackReserve;
    qword SizeOfStackCommit;
    qword SizeOfHeapReserve;
    qword SizeOfHeapCommit;
    dword LoaderFlags;
    dword NumberOfRvaAndSizes;
    struct IMAGE_DATA_DIRECTORY DataDirectory[16];
};

struct IMAGE_DATA_DIRECTORY {
    ImageBaseOffset32 VirtualAddress;
    dword Size;
};

typedef struct IMAGE_SECTION_HEADER IMAGE_SECTION_HEADER, *PIMAGE_SECTION_HEADER;

typedef union Misc Misc, *PMisc;

typedef enum SectionFlags {
    IMAGE_SCN_TYPE_NO_PAD=8,
    IMAGE_SCN_RESERVED_0001=16,
    IMAGE_SCN_CNT_CODE=32,
    IMAGE_SCN_CNT_INITIALIZED_DATA=64,
    IMAGE_SCN_CNT_UNINITIALIZED_DATA=128,
    IMAGE_SCN_LNK_OTHER=256,
    IMAGE_SCN_LNK_INFO=512,
    IMAGE_SCN_RESERVED_0040=1024,
    IMAGE_SCN_LNK_REMOVE=2048,
    IMAGE_SCN_LNK_COMDAT=4096,
    IMAGE_SCN_GPREL=32768,
    IMAGE_SCN_MEM_16BIT=131072,
    IMAGE_SCN_MEM_PURGEABLE=131072,
    IMAGE_SCN_MEM_LOCKED=262144,
    IMAGE_SCN_MEM_PRELOAD=524288,
    IMAGE_SCN_ALIGN_1BYTES=1048576,
    IMAGE_SCN_ALIGN_2BYTES=2097152,
    IMAGE_SCN_ALIGN_4BYTES=3145728,
    IMAGE_SCN_ALIGN_8BYTES=4194304,
    IMAGE_SCN_ALIGN_16BYTES=5242880,
    IMAGE_SCN_ALIGN_32BYTES=6291456,
    IMAGE_SCN_ALIGN_64BYTES=7340032,
    IMAGE_SCN_ALIGN_128BYTES=8388608,
    IMAGE_SCN_ALIGN_256BYTES=9437184,
    IMAGE_SCN_ALIGN_512BYTES=10485760,
    IMAGE_SCN_ALIGN_1024BYTES=11534336,
    IMAGE_SCN_ALIGN_2048BYTES=12582912,
    IMAGE_SCN_ALIGN_4096BYTES=13631488,
    IMAGE_SCN_ALIGN_8192BYTES=14680064,
    IMAGE_SCN_LNK_NRELOC_OVFL=16777216,
    IMAGE_SCN_MEM_DISCARDABLE=33554432,
    IMAGE_SCN_MEM_NOT_CACHED=67108864,
    IMAGE_SCN_MEM_NOT_PAGED=134217728,
    IMAGE_SCN_MEM_SHARED=268435456,
    IMAGE_SCN_MEM_EXECUTE=536870912,
    IMAGE_SCN_MEM_READ=1073741824,
    IMAGE_SCN_MEM_WRITE=2147483648
} SectionFlags;

union Misc {
    dword PhysicalAddress;
    dword VirtualSize;
};

struct IMAGE_SECTION_HEADER {
    char Name[8];
    union Misc Misc;
    ImageBaseOffset32 VirtualAddress;
    dword SizeOfRawData;
    dword PointerToRawData;
    dword PointerToRelocations;
    dword PointerToLinenumbers;
    word NumberOfRelocations;
    word NumberOfLinenumbers;
    enum SectionFlags Characteristics;
};

typedef struct IMAGE_NT_HEADERS64 IMAGE_NT_HEADERS64, *PIMAGE_NT_HEADERS64;

typedef struct IMAGE_FILE_HEADER IMAGE_FILE_HEADER, *PIMAGE_FILE_HEADER;

struct IMAGE_FILE_HEADER {
    word Machine; // 34404
    word NumberOfSections;
    dword TimeDateStamp;
    dword PointerToSymbolTable;
    dword NumberOfSymbols;
    word SizeOfOptionalHeader;
    word Characteristics;
};

struct IMAGE_OPTIONAL_HEADER64 {
    word Magic;
    byte MajorLinkerVersion;
    byte MinorLinkerVersion;
    dword SizeOfCode;
    dword SizeOfInitializedData;
    dword SizeOfUninitializedData;
    ImageBaseOffset32 AddressOfEntryPoint;
    ImageBaseOffset32 BaseOfCode;
    pointer64 ImageBase;
    dword SectionAlignment;
    dword FileAlignment;
    word MajorOperatingSystemVersion;
    word MinorOperatingSystemVersion;
    word MajorImageVersion;
    word MinorImageVersion;
    word MajorSubsystemVersion;
    word MinorSubsystemVersion;
    dword Win32VersionValue;
    dword SizeOfImage;
    dword SizeOfHeaders;
    dword CheckSum;
    word Subsystem;
    word DllCharacteristics;
    qword SizeOfStackReserve;
    qword SizeOfStackCommit;
    qword SizeOfHeapReserve;
    qword SizeOfHeapCommit;
    dword LoaderFlags;
    dword NumberOfRvaAndSizes;
    struct IMAGE_DATA_DIRECTORY DataDirectory[16];
};

struct IMAGE_NT_HEADERS64 {
    char Signature[4];
    struct IMAGE_FILE_HEADER FileHeader;
    struct IMAGE_OPTIONAL_HEADER64 OptionalHeader;
};

typedef struct _IMAGE_RUNTIME_FUNCTION_ENTRY _IMAGE_RUNTIME_FUNCTION_ENTRY, *P_IMAGE_RUNTIME_FUNCTION_ENTRY;

struct _IMAGE_RUNTIME_FUNCTION_ENTRY {
    ImageBaseOffset32 BeginAddress;
    dword EndAddress; // Apply ImageBaseOffset32 to see reference
    ImageBaseOffset32 UnwindInfoAddressOrData;
};

typedef struct IMAGE_THUNK_DATA64 IMAGE_THUNK_DATA64, *PIMAGE_THUNK_DATA64;

struct IMAGE_THUNK_DATA64 {
    qword StartAddressOfRawData;
    qword EndAddressOfRawData;
    qword AddressOfIndex;
    qword AddressOfCallBacks;
    dword SizeOfZeroFill;
    dword Characteristics;
};

typedef struct ostream ostream, *Postream;

struct ostream { // PlaceHolder Structure
};

typedef struct istream istream, *Pistream;

struct istream { // PlaceHolder Structure
};


// WARNING! conflicting data type names: /Demangler/std/__cxx11/string - /string

typedef struct Init Init, *PInit;

struct Init { // PlaceHolder Structure
};

typedef undefined __type;

typedef int (*_onexit_t)(void);

typedef void (*_invalid_parameter_handler)(wchar_t *, wchar_t *, wchar_t *, uint, uintptr_t);



undefined4 mingw_initltsdrot_force;
undefined4 mingw_initcharmax;
undefined _matherr;
undefined4 managedapp;
undefined4 _MINGW_INSTALL_DEBUG_MATHERR;
undefined4 mingw_app_type;
undefined4 mingw_initltsdyn_force;
undefined4 _fmode;
undefined4 mingw_initltssuo_force;
undefined DAT_00409000;
undefined4 _newmode;
undefined8 envp;
undefined8 argv;
undefined4 _dowildcard;
undefined4 argc;
undefined FUN_00401000;
undefined DAT_00405000;
undefined4 has_cctor;
undefined __mingw_winmain_lpCmdLine;
undefined *PTR___initenv_00410394;
IMAGE_DOS_HEADER IMAGE_DOS_HEADER_00400000;
undefined4 mainret;
undefined8 __mingw_oldexcpt_handler;
undefined8 __native_startup_lock;
undefined __mingw_winmain_hInstance;
undefined _gnu_exception_handler;
undefined4 __native_startup_state;
undefined __gcc_deregister_frame;
undefined _ZSt4cout;
undefined4 y;
undefined4 x;
undefined endl<char,std::char_traits<char>>;
undefined _ZSt3cin;
undefined ac;
undefined1 __ioinit;
undefined __tcf_0;
pointer p.93846;
undefined UNK_00404a68;
undefined __do_global_dtors;
undefined8 ___CTOR_LIST__;
undefined4 initialized;
undefined8 __security_cookie;
undefined8 __security_cookie_complement;
DWORD64 DAT_0040f3f8;
undefined DAT_0040f380;
undefined GS_ContextRecord;
undefined DAT_0040f7f0;
undefined GS_ExceptionRecord;
pointer GS_ExceptionPointers;
undefined DAT_0040f398;
undefined4 _CRT_MT;
undefined8 stUserMathErr;
undefined8 the_secs;
undefined4 maxSections;
pseudoRelocItemV2[2] pseudoRelocItemV2_ARRAY_0040657c;
undefined4 was_init.95174;
undefined4 __RUNTIME_PSEUDO_RELOC_LIST_END__;
undefined1 emu_xdata;
undefined4 was_here.95013;
undefined4 emu_pdata;
undefined __mingwthr_cs;
undefined8 key_dtor_list;
undefined4 __mingwthr_cs_init;
undefined8 handler;
undefined *PTR__acmdln_004103bc;
undefined *PTR__fmode_004103d4;

void FUN_00401000(void)

{
  return;
}



// WARNING: Removing unreachable block (ram,0x00401103)
// WARNING: Removing unreachable block (ram,0x0040110d)

undefined8 pre_c_init(void)

{
  undefined4 *puVar1;
  
  mingw_initltsdrot_force = 1;
  mingw_initltsdyn_force = 1;
  mingw_initltssuo_force = 1;
  mingw_initcharmax = 1;
  managedapp = 0;
  if (mingw_app_type == 0) {
    __set_app_type(1);
  }
  else {
    __set_app_type(2);
  }
  puVar1 = (undefined4 *)__p__fmode();
  *puVar1 = _fmode;
  _setargv();
  if (_MINGW_INSTALL_DEBUG_MATHERR == 1) {
    __mingw_setusermatherr(_matherr);
    return 0;
  }
  return 0;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address

void pre_cpp_init(void)

{
  _DAT_00409000 = _newmode;
  __getmainargs(&argc,&argv,&envp,_dowildcard,&DAT_00409000);
  return;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address

int __tmainCRTStartup(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  char cVar2;
  char **ppcVar3;
  int iVar4;
  longlong lVar5;
  undefined8 *puVar6;
  char *pcVar7;
  char **ppcVar8;
  size_t sVar9;
  void *_Dst;
  char **ppcVar10;
  bool bVar11;
  longlong lVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  LPSTARTUPINFOA p_Var15;
  undefined8 uVar16;
  ulonglong uVar17;
  longlong unaff_GS_OFFSET;
  _STARTUPINFOA local_a8;
  
  p_Var15 = &local_a8;
  for (lVar12 = 0xd; lVar12 != 0; lVar12 = lVar12 + -1) {
    *(undefined8 *)p_Var15 = 0;
    p_Var15 = (LPSTARTUPINFOA)&p_Var15->lpReserved;
  }
  uVar17 = (ulonglong)mingw_app_type;
  if (mingw_app_type != 0) {
    GetStartupInfoA(&local_a8);
  }
  lVar12 = *(longlong *)(*(longlong *)(unaff_GS_OFFSET + 0x30) + 8);
  while( true ) {
    lVar5 = 0;
    LOCK();
    if (__native_startup_lock == 0) {
      __native_startup_lock = lVar12;
    }
    else {
      lVar5 = __native_startup_lock;
    }
    UNLOCK();
    if (lVar5 == 0) {
      bVar11 = false;
      goto joined_r0x004011ff;
    }
    if (lVar12 == lVar5) break;
    Sleep(1000);
  }
  bVar11 = true;
joined_r0x004011ff:
  if (__native_startup_state == 1) {
    _amsg_exit(0x1f);
  }
  else if (__native_startup_state == 0) {
    __native_startup_state = 1;
    _initterm();
  }
  else {
    has_cctor = 1;
  }
  if (__native_startup_state == 1) {
    _initterm();
    __native_startup_state = 2;
  }
  if (!bVar11) {
    LOCK();
    __native_startup_lock = 0;
    UNLOCK();
  }
  uVar16 = 0;
  uVar14 = 2;
  uVar13 = 0;
  tls_callback_0(0,2);
  _pei386_runtime_relocator(uVar13,uVar14,uVar16,uVar17);
  __mingw_oldexcpt_handler = SetUnhandledExceptionFilter(_gnu_exception_handler);
  __mingw_init_ehandler();
  mingw_set_invalid_parameter_handler(FUN_00401000);
  _fpreset();
  ___mingw_winmain_hInstance = &IMAGE_DOS_HEADER_00400000;
  puVar6 = (undefined8 *)__p__acmdln();
  iVar4 = argc;
  bVar11 = false;
  pcVar7 = (char *)*puVar6;
  if (pcVar7 != (char *)0x0) {
    do {
      cVar2 = *pcVar7;
      if (cVar2 < '!') {
        if ((cVar2 == '\0') || (!bVar11)) goto LAB_004012d0;
        bVar11 = true;
      }
      else if (cVar2 == '\"') {
        bVar11 = (bool)(bVar11 ^ 1);
      }
      pcVar7 = pcVar7 + 1;
    } while( true );
  }
  goto LAB_004012f7;
LAB_004012d0:
  if (cVar2 != '\0') {
    do {
      pcVar7 = pcVar7 + 1;
      if (*pcVar7 == '\0') break;
    } while (*pcVar7 < '!');
  }
  ___mingw_winmain_lpCmdLine = pcVar7;
LAB_004012f7:
  if ((mingw_app_type != 0) && (_DAT_00405000 = 10, ((byte)local_a8.dwFlags & 1) != 0)) {
    _DAT_00405000 = (uint)local_a8.wShowWindow;
  }
  iVar1 = argc + 1;
  ppcVar8 = malloc((longlong)iVar1 * 8);
  ppcVar3 = argv;
  ppcVar10 = ppcVar8;
  if (0 < iVar4) {
    lVar12 = 0;
    do {
      sVar9 = strlen(*(char **)((longlong)ppcVar3 + lVar12));
      _Dst = malloc(sVar9 + 1);
      *(void **)((longlong)ppcVar8 + lVar12) = _Dst;
      puVar6 = (undefined8 *)((longlong)ppcVar3 + lVar12);
      lVar12 = lVar12 + 8;
      memcpy(_Dst,(void *)*puVar6,sVar9 + 1);
    } while ((ulonglong)(iVar4 - 1) * 8 + 8 != lVar12);
    ppcVar10 = ppcVar8 + (longlong)iVar1 + -1;
  }
  *ppcVar10 = (char *)0x0;
  argv = ppcVar8;
  __main();
  iVar4 = argc;
  *(char ***)__initenv_exref = envp;
  mainret = main(iVar4,argv,envp);
  if (managedapp == 0) {
                    // WARNING: Subroutine does not return
    exit(mainret);
  }
  if (has_cctor == 0) {
    _cexit();
  }
  return mainret;
}



void WinMainCRTStartup(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  mingw_app_type = 1;
  __security_init_cookie();
  __tmainCRTStartup(param_1,param_2,param_3);
  return;
}



void mainCRTStartup(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  mingw_app_type = 0;
  __security_init_cookie();
  __tmainCRTStartup(param_1,param_2,param_3);
  return;
}



int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return -(uint)(p_Var1 == (_onexit_t)0x0);
}



void __gcc_register_frame(void)

{
  atexit(__gcc_deregister_frame);
  return;
}



void __gcc_deregister_frame(void)

{
  return;
}



// arout(int*, int)

void arout(longlong param_1,int param_2)

{
  ostream *poVar1;
  int local_c;
  
  std::operator<<((ostream *)&_ZSt4cout,'(');
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    if (local_c == param_2 + -1) {
      poVar1 = (ostream *)
               std::ostream::operator<<
                         ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
      std::operator<<(poVar1,')');
    }
    else {
      poVar1 = (ostream *)
               std::ostream::operator<<
                         ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
      std::operator<<(poVar1,',');
    }
  }
  return;
}



// txar(char*)

int * txar(char *param_1)

{
  int iVar1;
  size_t sVar2;
  longlong lVar3;
  int *piVar4;
  double dVar5;
  int local_78 [21];
  int local_24;
  int local_20;
  int local_1c;
  
  piVar4 = local_78;
  for (lVar3 = 10; lVar3 != 0; lVar3 = lVar3 + -1) {
    piVar4[0] = 0;
    piVar4[1] = 0;
    piVar4 = piVar4 + 2;
  }
  sVar2 = strlen(param_1);
  local_24 = (int)sVar2;
  local_1c = 0;
  for (local_20 = 0; local_20 < local_24; local_20 = local_20 + (int)dVar5) {
    iVar1 = atoi(param_1 + local_20);
    local_78[local_1c] = iVar1;
    dVar5 = _text__ZSt5log10IiEN9__gnu_cxx11__enable_ifIXsrSt12__is_integerIT_E7__valueEdE6__typeES3_
                      (local_78[local_1c] * 100 + 1);
    local_1c = local_1c + 1;
  }
  return local_78;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// txma(char*)

longlong * txma(char *param_1)

{
  char *pcVar1;
  size_t sVar2;
  char local_8e98 [48];
  char local_8e68 [10000];
  int local_6758 [6000];
  longlong local_998 [302];
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  int *local_18;
  int local_10;
  int local_c;
  
  local_10 = 0x4016a9;
  local_c = 0;
  local_24 = 0;
  local_28 = 0;
  memset(local_6758,0,24000);
  local_8e98[0] = '\0';
  local_8e98[1] = '\0';
  local_8e98[2] = '\0';
  local_8e98[3] = '\0';
  local_8e98[4] = '\0';
  local_8e98[5] = '\0';
  local_8e98[6] = '\0';
  local_8e98[7] = '\0';
  local_8e98[8] = '\0';
  local_8e98[9] = '\0';
  local_8e98[10] = '\0';
  local_8e98[0xb] = '\0';
  local_8e98[0xc] = '\0';
  local_8e98[0xd] = '\0';
  local_8e98[0xe] = '\0';
  local_8e98[0xf] = '\0';
  local_8e98[0x10] = '\0';
  local_8e98[0x11] = '\0';
  local_8e98[0x12] = '\0';
  local_8e98[0x13] = '\0';
  local_8e98[0x14] = '\0';
  local_8e98[0x15] = '\0';
  local_8e98[0x16] = '\0';
  local_8e98[0x17] = '\0';
  local_8e98[0x18] = '\0';
  local_8e98[0x19] = '\0';
  local_8e98[0x1a] = '\0';
  local_8e98[0x1b] = '\0';
  local_8e98[0x1c] = '\0';
  local_8e98[0x1d] = '\0';
  local_8e98[0x1e] = '\0';
  local_8e98[0x1f] = '\0';
  local_8e98[0x20] = '\0';
  local_8e98[0x21] = '\0';
  local_8e98[0x22] = '\0';
  local_8e98[0x23] = '\0';
  local_8e98[0x24] = '\0';
  local_8e98[0x25] = '\0';
  local_8e98[0x26] = '\0';
  local_8e98[0x27] = '\0';
  strcpy(local_8e68,param_1);
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_20 = strchr(local_8e68,0x28);
    local_10 = 0;
    while( true ) {
      local_20 = local_20 + 1;
      pcVar1 = strchr(local_8e68,0x29);
      if (pcVar1 <= local_20) break;
      local_8e98[local_10] = *local_20;
      local_10 = local_10 + 1;
    }
    local_18 = txar(local_8e98);
    for (local_10 = 0; local_10 < 0x14; local_10 = local_10 + 1) {
      local_6758[(longlong)local_c * 0x14 + (longlong)local_10] = *local_18;
      local_18 = local_18 + 1;
    }
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
    if (x == 1) {
      sVar2 = strlen(local_8e98);
      y = (int)(sVar2 >> 1) + 1;
    }
    x = x + 1;
    for (local_10 = 0; local_10 < 0x28; local_10 = local_10 + 1) {
      local_8e98[local_10] = '\0';
    }
    pcVar1 = strchr(local_8e68,0x28);
    *pcVar1 = ',';
    pcVar1 = strchr(local_8e68,0x29);
    if (pcVar1[1] == '\0') break;
    pcVar1 = strchr(local_8e68,0x29);
    *pcVar1 = ',';
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
  }
  return local_998;
}



// maout(int**, int, int)

void maout(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    arout(*(longlong *)(param_1 + (longlong)local_c * 8),param_3);
  }
  std::ostream::operator<<((ostream *)&_ZSt4cout,std::endl<>);
  return;
}



// comp(int*, int*)

undefined8 comp(longlong param_1,longlong param_2)

{
  undefined8 uVar1;
  int local_c;
  
  local_c = 0;
  while ((local_c < 300 &&
         (*(int *)(param_1 + (longlong)local_c * 4) == *(int *)(param_2 + (longlong)local_c * 4))))
  {
    local_c = local_c + 1;
  }
  if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4)) {
    uVar1 = 0xffffffff;
  }
  else if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



// max2(int, int)

int max2(int param_1,int param_2)

{
  if (param_2 <= param_1) {
    param_2 = param_1;
  }
  return param_2;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// limit(char*)

void limit(char *param_1)

{
  int iVar1;
  ostream *this;
  longlong local_6738 [300];
  undefined4 local_5dd8 [6000];
  longlong *local_18;
  undefined4 uStack_10;
  int local_c;
  
  uStack_10 = 0x401abc;
  local_c = 0;
  memset(local_5dd8,0,24000);
  local_c = 0;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 <= local_c) break;
    local_5dd8[(longlong)local_c + 0x14] = 1;
    local_c = local_c + 1;
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_6738[local_c] = (longlong)(local_5dd8 + (longlong)local_c * 0x14);
  }
  local_18 = local_6738;
  iVar1 = atoi(param_1);
  if (iVar1 == 0) {
    this = std::operator<<((ostream *)&_ZSt4cout,"(0)(0)");
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    iVar1 = atoi(param_1);
    maout((longlong)local_18,2,iVar1);
  }
  return;
}



// type0(char*)

void type0(char *param_1)

{
  bool bVar1;
  size_t sVar2;
  ostream *poVar3;
  longlong *plVar4;
  int local_c;
  
  sVar2 = strlen(param_1);
  if (sVar2 < 3) {
    poVar3 = std::operator<<((ostream *)&_ZSt4cout,'1');
    std::ostream::operator<<(poVar3,std::endl<>);
  }
  else {
    bVar1 = true;
    plVar4 = txma(param_1);
    for (local_c = 0; local_c < y; local_c = local_c + 1) {
      if (*(int *)((longlong)local_c * 4 + plVar4[(longlong)x + -1]) != 0) {
        bVar1 = false;
      }
    }
    if (bVar1) {
      poVar3 = std::operator<<((ostream *)&_ZSt4cout,'2');
      std::ostream::operator<<(poVar3,std::endl<>);
    }
    else {
      poVar3 = std::operator<<((ostream *)&_ZSt4cout,'3');
      std::ostream::operator<<(poVar3,std::endl<>);
    }
  }
  return;
}



// precursor(char*)

void precursor(char *param_1)

{
  longlong *plVar1;
  ostream *this;
  
  plVar1 = txma(param_1);
  if (x == 1) {
    this = std::operator<<((ostream *)&_ZSt4cout,'0');
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    maout((longlong)plVar1,x + -1,y);
  }
  return;
}



// expand(char*, char*)

void expand(char *param_1,char *param_2)

{
  int iVar1;
  longlong *plVar2;
  ostream *poVar3;
  longlong local_28;
  int local_10;
  int local_c;
  
  iVar1 = atoi(param_1);
  plVar2 = txma(param_2);
  for (local_c = 0; local_c < x; local_c = local_c + 1) {
    for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
      *(undefined4 *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28) =
           *(undefined4 *)(plVar2[local_c] + (longlong)local_10 * 4);
    }
  }
  if (iVar1 == 0) {
    maout((longlong)plVar2,x + -1,y);
  }
  else {
    Ex(local_28,iVar1);
    for (local_c = 0; local_c < x; local_c = local_c + 1) {
      std::operator<<((ostream *)&_ZSt4cout,'(');
      for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
        if (local_10 == y + -1) {
          poVar3 = (ostream *)
                   std::ostream::operator<<
                             ((ostream *)&_ZSt4cout,
                              *(int *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28)
                             );
          std::operator<<(poVar3,')');
        }
        else {
          poVar3 = (ostream *)
                   std::ostream::operator<<
                             ((ostream *)&_ZSt4cout,
                              *(int *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28)
                             );
          std::operator<<(poVar3,',');
        }
      }
    }
    std::ostream::operator<<((ostream *)&_ZSt4cout,std::endl<>);
  }
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// compare0(char*, char*)

void compare0(char *param_1,char *param_2)

{
  bool bVar1;
  int iVar2;
  size_t sVar3;
  ostream *poVar4;
  undefined8 uVar5;
  undefined4 local_5de8 [6000];
  int local_28;
  int local_24;
  longlong *local_20;
  int local_18;
  int local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)0x401f3f;
  sVar3 = strlen(param_2);
  if (sVar3 < 3) {
    poVar4 = std::operator<<((ostream *)&_ZSt4cout,'1');
    std::ostream::operator<<(poVar4,std::endl<>);
  }
  else {
    sVar3 = strlen(param_1);
    if (2 < sVar3) {
      memset(local_5de8,0,24000);
      local_20 = txma(param_1);
      for (local_14 = 0; local_14 < 300; local_14 = local_14 + 1) {
        for (local_18 = 0; local_18 < 0x14; local_18 = local_18 + 1) {
          local_5de8[(longlong)local_14 * 0x14 + (longlong)local_18] =
               *(undefined4 *)((longlong)local_18 * 4 + local_20[local_14]);
        }
      }
      local_24 = x;
      x = 0;
      local_20 = txma(param_2);
      local_14 = 0;
      local_10 = local_5de8;
      while( true ) {
        uVar5 = comp(local_20[local_14],(longlong)local_10);
        if (((int)uVar5 == 0) && (iVar2 = max2(x,local_24), local_14 < iVar2)) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if (!bVar1) break;
        local_14 = local_14 + 1;
        local_10 = local_5de8 + (longlong)local_14 * 0x14;
      }
      uVar5 = comp(local_20[local_14],(longlong)local_10);
      local_28 = (int)uVar5;
      if ((local_28 == -1) || ((local_28 == 0 && (x <= local_24)))) {
        poVar4 = std::operator<<((ostream *)&_ZSt4cout,'1');
        std::ostream::operator<<(poVar4,std::endl<>);
        return;
      }
      poVar4 = std::operator<<((ostream *)&_ZSt4cout,'2');
      std::ostream::operator<<(poVar4,std::endl<>);
      return;
    }
    poVar4 = std::operator<<((ostream *)&_ZSt4cout,'2');
    std::ostream::operator<<(poVar4,std::endl<>);
  }
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe

int __cdecl main(int _Argc,char **_Argv,char **_Env)

{
  undefined1 *puVar1;
  char *pcVar2;
  char *pcVar3;
  string local_27c8 [32];
  string local_27a8 [32];
  string local_2788 [32];
  string local_2768 [32];
  string local_2748 [32];
  undefined1 local_2728 [10000];
  undefined8 uStack_18;
  
  uStack_18 = 0x402200;
  __main();
  puts("Ordinal Notation Protocol 2");
  name0();
  do {
    x = 0;
    y = 0;
    memset(local_2728,0,10000);
    std::__cxx11::string::string(local_27c8);
    std::__cxx11::string::string(local_27a8);
    std::__cxx11::string::string(local_2788);
    std::__cxx11::string::string(local_2768);
    std::__cxx11::string::string(local_2748);
    std::getline<>((istream *)&_ZSt3cin,local_27c8);
    puVar1 = (undefined1 *)std::__cxx11::string::operator[]((ulonglong)local_27c8);
    switch(*puVar1) {
    case 0x31:
      std::getline<>((istream *)&_ZSt3cin,local_27a8);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      limit(pcVar2);
      break;
    case 0x32:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      type0(pcVar2);
      break;
    case 0x33:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      precursor(pcVar2);
      break;
    case 0x34:
      std::getline<>((istream *)&_ZSt3cin,local_27a8);
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      expand(pcVar3,pcVar2);
      break;
    case 0x35:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      std::getline<>((istream *)&_ZSt3cin,local_2768);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      compare0(pcVar3,pcVar2);
    }
    std::__cxx11::string::~string(local_2748);
    std::__cxx11::string::~string(local_2768);
    std::__cxx11::string::~string(local_2788);
    std::__cxx11::string::~string(local_27a8);
    std::__cxx11::string::~string(local_27c8);
  } while( true );
}



// name0()

void name0(void)

{
  puts("Parented Predecessor Matrix 2");
  return;
}



// precpr(int*, int*, int)

undefined8 precpr(longlong param_1,longlong param_2,int param_3)

{
  int local_c;
  
  local_c = 0;
  while( true ) {
    if (param_3 < local_c) {
      return 0;
    }
    if (*(int *)(param_1 + (longlong)(local_c * 0x14) * 4) <
        *(int *)(param_2 + (longlong)(local_c * 0x14) * 4)) break;
    if (*(int *)(param_2 + (longlong)(local_c * 0x14) * 4) <
        *(int *)(param_1 + (longlong)(local_c * 0x14) * 4)) {
      return 1;
    }
    local_c = local_c + 1;
  }
  return 2;
}



// precpr2(int*, int*, int)

undefined8 precpr2(longlong param_1,longlong param_2,int param_3)

{
  int local_4d8 [303];
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  
  memset(local_4d8,0,0x4b0);
  local_10 = (int *)(param_1 + (longlong)(param_3 * 0x14) * 4 + -4);
  local_18 = 0;
  while( true ) {
    if ((longlong)local_10 - param_1 < -0x10) {
      local_18 = local_18 + -1;
      local_1c = 0;
      while( true ) {
        if (local_18 < local_1c) {
          return 0;
        }
        if (*(int *)(param_1 +
                    (longlong)(((param_3 - x) + local_4d8[local_18 - local_1c]) * 0x14) * 4) <
            *(int *)(param_1 +
                    (longlong)(((param_3 - x) + local_4d8[local_14 - local_1c]) * 0x14) * 4)) break;
        if ((local_14 - local_1c < 0) ||
           (*(int *)(param_1 +
                    (longlong)(((param_3 - x) + local_4d8[local_14 - local_1c]) * 0x14) * 4) <
            *(int *)(param_1 +
                    (longlong)(((param_3 - x) + local_4d8[local_18 - local_1c]) * 0x14) * 4))) {
          return 1;
        }
        local_1c = local_1c + 1;
      }
      return 2;
    }
    local_4d8[local_18] = ((int)(((longlong)local_10 + (4 - param_1) >> 2) / 0x14) + x) - param_3;
    if ((longlong)local_10 - param_2 == -4) {
      local_14 = local_18;
    }
    if ((*local_10 == 0) && ((longlong)local_10 - param_1 != -4)) break;
    local_10 = (int *)(param_1 + (longlong)(((param_3 - x) + *local_10) * 0x14) * 4 + -4);
    local_18 = local_18 + 1;
  }
  return 0;
}



// WARNING: Removing unreachable block (ram,0x004029d0)
// WARNING: Removing unreachable block (ram,0x004029da)
// Ex(int (*) [20], int)

void Ex(longlong param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 local_88 [10];
  int local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  puVar5 = local_88;
  for (lVar4 = 10; lVar4 != 0; lVar4 = lVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  local_28 = 1;
  for (local_20 = 0; local_20 < x; local_20 = local_20 + 1) {
    for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
      *(undefined4 *)(&ac + ((longlong)local_20 * 0x14 + (longlong)local_24) * 4) =
           *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4);
    }
  }
  local_1c = 0;
  while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) != 0) {
    local_1c = local_1c + 1;
  }
  iVar1 = local_1c + -1;
  local_2c = *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) + -1;
  local_30 = (x + -1) - local_2c;
  if ((x == 2) && (y != 1)) {
    y = y + -1;
  }
  local_34 = 1;
  local_38 = 2;
  if (iVar1 < 1) {
    local_1c = iVar1;
    for (local_24 = x + -2; local_2c < local_24; local_24 = local_24 + -1) {
      if ((*(int *)((longlong)local_24 * 0x50 + param_1 + (longlong)local_1c * 4) ==
           *(int *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_1c * 4)) &&
         (uVar3 = precpr(param_1 + ((longlong)local_1c + (longlong)(local_2c * 0x14)) * 4,
                         ((longlong)local_1c + (longlong)(local_24 * 0x14)) * 4 + param_1,local_30),
         (int)uVar3 != 1)) {
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      if (bVar2) {
        local_28 = 0;
      }
    }
  }
  else {
    local_20 = *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)(local_1c + -2) * 4);
    local_1c = iVar1;
    for (; local_20 = local_20 + -1, local_2c < local_20;
        local_20 = *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)(local_1c + -1) * 4)) {
      if ((*(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_1c * 4) ==
           *(int *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_1c * 4)) &&
         (uVar3 = precpr2(param_1 + ((longlong)local_1c + (longlong)(local_2c * 0x14)) * 4,
                          ((longlong)local_1c + (longlong)(local_20 * 0x14)) * 4 + param_1,local_30)
         , (int)uVar3 != 1)) {
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      if (bVar2) {
        local_28 = 0;
      }
    }
  }
  local_24 = local_1c;
  if (local_38 == 1) {
    if (local_28 == 1) {
      *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) =
           *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) + -1;
    }
    else {
      *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) =
           *(undefined4 *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_1c * 4);
    }
    while (local_24 = local_24 + 1,
          *(int *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_24 * 4) != 0) {
      *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_24 * 4) =
           *(undefined4 *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_24 * 4);
    }
  }
  else if (local_38 == 2) {
    if (local_28 == 1) {
      *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) =
           *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) + -1;
    }
    else {
      *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) =
           *(undefined4 *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_1c * 4);
    }
    while (local_24 = local_24 + 1,
          *(int *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_24 * 4) != 0) {
      *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_24 * 4) =
           (*(int *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_24 * 4) +
           *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4)) -
           *(int *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_1c * 4);
    }
  }
  else if (local_38 == 0) {
    if (local_28 == 1) {
      *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) =
           *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) + -1;
    }
    else {
      *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) =
           *(undefined4 *)((longlong)local_2c * 0x50 + param_1 + (longlong)local_1c * 4);
    }
  }
  for (local_20 = x; local_20 <= param_2 * local_30 + x; local_20 = local_20 + 1) {
    if (((local_20 - local_2c) / local_30) * local_30 == local_20 - local_2c) {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if (local_24 < local_1c) {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - local_30) * 0x50 + param_1 + (longlong)local_24 * 4) +
               local_30;
        }
        else {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - local_30) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
      }
    }
    else {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if (local_2c <
            *(int *)((longlong)(local_20 - local_30) * 0x50 + param_1 + (longlong)local_24 * 4)) {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - local_30) * 0x50 + param_1 + (longlong)local_24 * 4) +
               local_30;
        }
        else {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - local_30) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
      }
    }
  }
  x = param_2 * local_30 + x + -1;
  return;
}



void __tcf_0(void)

{
  std::ios_base::Init::~Init((Init *)&std::__ioinit);
  return;
}



// __static_initialization_and_destruction_0(int, int)

void __static_initialization_and_destruction_0(int param_1,int param_2)

{
  if ((param_1 == 1) && (param_2 == 0xffff)) {
    std::ios_base::Init::Init((Init *)&std::__ioinit);
    atexit(__tcf_0);
  }
  return;
}



void _GLOBAL__sub_I_fn(void)

{
  __static_initialization_and_destruction_0(1,0xffff);
  return;
}



// std::ostream& std::TEMPNAMEPLACEHOLDERVALUE(std::ostream&, char)

ostream * std::operator<<(ostream *param_1,char param_2)

{
  ostream *poVar1;
  
                    // WARNING: Could not recover jumptable at 0x00403278. Too many branches
                    // WARNING: Treating indirect jump as call
  poVar1 = std::operator<<(param_1,param_2);
  return poVar1;
}



// std::ostream& std::TEMPNAMEPLACEHOLDERVALUE(std::ostream&, char const*)

ostream * std::operator<<(ostream *param_1,char *param_2)

{
  ostream *poVar1;
  
                    // WARNING: Could not recover jumptable at 0x00403280. Too many branches
                    // WARNING: Treating indirect jump as call
  poVar1 = std::operator<<(param_1,param_2);
  return poVar1;
}



// std::istream& std::getline<char, std::char_traits<char>, std::allocator<char> >(std::istream&,
// std::__cxx11::string&)

istream * std::getline<>(istream *param_1,string *param_2)

{
  istream *piVar1;
  
                    // WARNING: Could not recover jumptable at 0x00403288. Too many branches
                    // WARNING: Treating indirect jump as call
  piVar1 = std::getline<>(param_1,param_2);
  return piVar1;
}



// std::ostream& std::endl<char, std::char_traits<char> >(std::ostream&)

ostream * std::endl<>(ostream *param_1)

{
  ostream *poVar1;
  
                    // WARNING: Could not recover jumptable at 0x00403290. Too many branches
                    // WARNING: Treating indirect jump as call
  poVar1 = std::endl<>(param_1);
  return poVar1;
}



// std::ios_base::Init::~Init()

void __thiscall std::ios_base::Init::~Init(Init *this)

{
                    // WARNING: Could not recover jumptable at 0x00403298. Too many branches
                    // WARNING: Treating indirect jump as call
  std::ios_base::Init::~Init(this);
  return;
}



// std::ios_base::Init::Init()

void __thiscall std::ios_base::Init::Init(Init *this)

{
                    // WARNING: Could not recover jumptable at 0x004032a0. Too many branches
                    // WARNING: Treating indirect jump as call
  std::ios_base::Init::Init(this);
  return;
}



// std::__cxx11::string::operator[](unsigned long long)

void std::__cxx11::string::operator[](ulonglong param_1)

{
                    // WARNING: Could not recover jumptable at 0x004032a8. Too many branches
                    // WARNING: Treating indirect jump as call
  std::__cxx11::string::operator[](param_1);
  return;
}



// std::__cxx11::string::~string()

void __thiscall std::__cxx11::string::~string(string *this)

{
                    // WARNING: Could not recover jumptable at 0x004032b0. Too many branches
                    // WARNING: Treating indirect jump as call
  std::__cxx11::string::~string(this);
  return;
}



// std::__cxx11::string::string()

void __thiscall std::__cxx11::string::string(string *this)

{
                    // WARNING: Could not recover jumptable at 0x004032b8. Too many branches
                    // WARNING: Treating indirect jump as call
  std::__cxx11::string::string(this);
  return;
}



// std::ostream::TEMPNAMEPLACEHOLDERVALUE(int)

void __thiscall std::ostream::operator<<(ostream *this,int param_1)

{
                    // WARNING: Could not recover jumptable at 0x004032c0. Too many branches
                    // WARNING: Treating indirect jump as call
  std::ostream::operator<<(this,param_1);
  return;
}



// std::ostream::TEMPNAMEPLACEHOLDERVALUE(std::ostream& (*)(std::ostream&))

void __thiscall std::ostream::operator<<(ostream *this,_func_ostream_ptr_ostream_ptr *param_1)

{
                    // WARNING: Could not recover jumptable at 0x004032c8. Too many branches
                    // WARNING: Treating indirect jump as call
  std::ostream::operator<<(this,param_1);
  return;
}



// std::__cxx11::string::c_str() const

void std::__cxx11::string::c_str(void)

{
                    // WARNING: Could not recover jumptable at 0x004032d0. Too many branches
                    // WARNING: Treating indirect jump as call
  std::__cxx11::string::c_str();
  return;
}



void __do_global_dtors(void)

{
  code *pcVar1;
  
  pcVar1 = *(code **)p_93846;
  while (pcVar1 != (code *)0x0) {
    (*pcVar1)();
    pcVar1 = *(code **)(p_93846 + 8);
    p_93846 = p_93846 + 8;
  }
  return;
}



void __do_global_ctors(void)

{
  int iVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  
  uVar2 = 0;
  while( true ) {
    iVar1 = (int)uVar2;
    if ((&___CTOR_LIST__)[iVar1 + 1] == 0) break;
    uVar2 = (ulonglong)(iVar1 + 1);
  }
  if (iVar1 != 0) {
    puVar3 = &___CTOR_LIST__ + uVar2;
    do {
      (*(code *)*puVar3)();
      puVar3 = puVar3 + -1;
    } while (puVar3 != (undefined8 *)(&UNK_00404a68 + (uVar2 - (iVar1 - 1)) * 8));
  }
  atexit(__do_global_dtors);
  return;
}



void __main(void)

{
  if (initialized == 0) {
    initialized = 1;
    __do_global_ctors();
    return;
  }
  return;
}



void _text(void)

{
                    // WARNING: Could not recover jumptable at 0x004033b0. Too many branches
                    // WARNING: Treating indirect jump as call
  __lconv_init();
  return;
}



int __cdecl _setargv(void)

{
  return 0;
}



void __cdecl __security_init_cookie(void)

{
  _FILETIME _Var1;
  DWORD DVar2;
  DWORD DVar3;
  DWORD DVar4;
  _FILETIME local_38;
  LARGE_INTEGER local_30;
  
  local_38.dwLowDateTime = 0;
  local_38.dwHighDateTime = 0;
  if (__security_cookie != 0x2b992ddfa232) {
    __security_cookie_complement = ~__security_cookie;
    return;
  }
  GetSystemTimeAsFileTime(&local_38);
  _Var1 = local_38;
  DVar2 = GetCurrentProcessId();
  DVar3 = GetCurrentThreadId();
  DVar4 = GetTickCount();
  QueryPerformanceCounter(&local_30);
  __security_cookie =
       ((ulonglong)DVar4 ^
       (ulonglong)DVar3 ^ (ulonglong)DVar2 ^ (ulonglong)_Var1 ^ local_30.QuadPart) & 0xffffffffffff;
  if (__security_cookie == 0x2b992ddfa232) {
    __security_cookie_complement = 0xffffd466d2205dcc;
    __security_cookie = 0x2b992ddfa233;
  }
  else {
    __security_cookie_complement = ~__security_cookie;
  }
  return;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address

void __cdecl __report_gsfailure(uintptr_t _StackCookie)

{
  DWORD64 ControlPc;
  PRUNTIME_FUNCTION FunctionEntry;
  HANDLE hProcess;
  DWORD64 unaff_retaddr;
  DWORD64 local_40;
  ulonglong local_38;
  PVOID local_30;
  undefined8 local_28;
  undefined8 local_20;
  
  RtlCaptureContext(&GS_ContextRecord);
  ControlPc = DAT_0040f3f8;
  FunctionEntry = RtlLookupFunctionEntry(DAT_0040f3f8,&local_40,(PUNWIND_HISTORY_TABLE)0x0);
  if (FunctionEntry == (PRUNTIME_FUNCTION)0x0) {
    _DAT_0040f398 = (undefined1 *)((longlong)register0x00000020 + -0x10);
    DAT_0040f3f8 = unaff_retaddr;
  }
  else {
    RtlVirtualUnwind(0,local_40,ControlPc,FunctionEntry,(PCONTEXT)&GS_ContextRecord,&local_30,
                     &local_38,(PKNONVOLATILE_CONTEXT_POINTERS)0x0);
  }
  _DAT_0040f7f0 = DAT_0040f3f8;
  _GS_ExceptionRecord = 0x1c0000409;
  local_28 = __security_cookie;
  local_20 = __security_cookie_complement;
  _DAT_0040f380 = _StackCookie;
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  UnhandledExceptionFilter((_EXCEPTION_POINTERS *)&GS_ExceptionPointers);
  hProcess = GetCurrentProcess();
  TerminateProcess(hProcess,0xc0000409);
                    // WARNING: Subroutine does not return
  abort();
}



undefined8 tls_callback_1(undefined8 param_1,int param_2)

{
  if ((param_2 == 3) || (param_2 == 0)) {
    __mingw_TLScallback(param_1,param_2);
    return 1;
  }
  return 1;
}



// WARNING: Removing unreachable block (ram,0x00403623)
// WARNING: Removing unreachable block (ram,0x0040362b)
// WARNING: Removing unreachable block (ram,0x0040362d)
// WARNING: Removing unreachable block (ram,0x00403636)

undefined8 tls_callback_0(undefined8 param_1,int param_2)

{
  if (_CRT_MT != 2) {
    _CRT_MT = 2;
  }
  if ((param_2 == 2) || (param_2 != 1)) {
    return 1;
  }
  __mingw_TLScallback(param_1,1);
  return 1;
}



undefined8 __tlregdtor(void)

{
  return 0;
}



void _text(undefined4 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
          undefined8 param_5)

{
  undefined4 local_38 [2];
  undefined8 local_30;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  
  if (stUserMathErr != (code *)0x0) {
    local_18 = param_5;
    local_38[0] = param_1;
    local_30 = param_2;
    local_28 = param_3;
    local_20 = param_4;
    (*stUserMathErr)(local_38);
  }
  return;
}



void __mingw_setusermatherr(undefined8 param_1)

{
  stUserMathErr = param_1;
  __setusermatherr();
  return;
}



int __cdecl _matherr(_exception *_Except)

{
  double param6;
  double param5;
  double param4;
  char *param3;
  FILE *param0;
  char *param2;
  
  switch(_Except->type) {
  default:
    param2 = "Unknown error";
    break;
  case 1:
    param2 = "Argument domain error (DOMAIN)";
    break;
  case 2:
    param2 = "Argument singularity (SIGN)";
    break;
  case 3:
    param2 = "Overflow range error (OVERFLOW)";
    break;
  case 4:
    param2 = "The result is too small to be represented (UNDERFLOW)";
    break;
  case 5:
    param2 = "Total loss of significance (TLOSS)";
    break;
  case 6:
    param2 = "Partial loss of significance (PLOSS)";
  }
  param3 = _Except->name;
  param6 = _Except->retval;
  param5 = _Except->arg2;
  param4 = _Except->arg1;
  param0 = __acrt_iob_func(2);
  fprintf(param0,"_matherr(): %s in %s(%g, %g)  (retval=%g)\n",param2,param3,param4,param5,param6);
  return 0;
}



void __cdecl _fpreset(void)

{
  return;
}



undefined8 _decode_pointer(undefined8 param_1)

{
  return param_1;
}



undefined8 _encode_pointer(undefined8 param_1)

{
  return param_1;
}



void __write_memory_part_0
               (undefined4 *param_1,undefined4 *param_2,ulonglong param_3,undefined8 param_4)

{
  uint uVar1;
  BOOL BVar2;
  DWORD DVar3;
  ulonglong *puVar4;
  longlong lVar5;
  undefined4 *puVar6;
  IMAGE_DOS_HEADER *pIVar7;
  SIZE_T SVar8;
  int iVar9;
  ulonglong uVar10;
  longlong lVar11;
  PDWORD lpflOldProtect;
  uint uVar12;
  undefined8 uVar13;
  _MEMORY_BASIC_INFORMATION local_58;
  
  lVar11 = (longlong)maxSections;
  uVar10 = param_3;
  if (maxSections < 1) {
    lVar11 = 0;
  }
  else {
    iVar9 = 0;
    puVar4 = (ulonglong *)(the_secs + 0x18);
    do {
      if (((undefined4 *)*puVar4 <= param_1) &&
         (uVar10 = (ulonglong)*(uint *)(puVar4[1] + 8),
         param_1 < (undefined4 *)((longlong)*puVar4 + uVar10))) goto LAB_004038d5;
      iVar9 = iVar9 + 1;
      puVar4 = puVar4 + 5;
    } while (iVar9 != maxSections);
  }
  lVar5 = __mingw_GetSectionForAddress((longlong)param_1);
  if (lVar5 == 0) {
                    // WARNING: Subroutine does not return
    __report_error("Address %p has no image-section",param_1,uVar10,param_4);
  }
  lVar11 = lVar11 * 0x28;
  puVar6 = (undefined4 *)(the_secs + lVar11);
  *(longlong *)(puVar6 + 8) = lVar5;
  *puVar6 = 0;
  pIVar7 = _GetPEImageBase();
  uVar12 = *(uint *)(lVar5 + 0xc);
  *(char **)(the_secs + 0x18 + lVar11) = pIVar7->e_magic + uVar12;
  SVar8 = VirtualQuery(pIVar7->e_magic + uVar12,&local_58,0x30);
  if (SVar8 == 0) {
                    // WARNING: Subroutine does not return
    __report_error("  VirtualQuery failed for %d bytes at address %p",
                   (ulonglong)*(uint *)(lVar5 + 8),*(undefined8 *)(the_secs + 0x18 + lVar11),param_4
                  );
  }
  if (((local_58.Protect - 4 & 0xfffffffb) != 0) && ((local_58.Protect - 0x40 & 0xffffffbf) != 0)) {
    lpflOldProtect = (PDWORD)(lVar11 + the_secs);
    uVar13 = 0x40;
    *(PVOID *)(lpflOldProtect + 2) = local_58.BaseAddress;
    *(SIZE_T *)(lpflOldProtect + 4) = local_58.RegionSize;
    BVar2 = VirtualProtect(local_58.BaseAddress,local_58.RegionSize,0x40,lpflOldProtect);
    if (BVar2 == 0) {
      DVar3 = GetLastError();
                    // WARNING: Subroutine does not return
      __report_error("  VirtualProtect failed with code 0x%x",(ulonglong)DVar3,uVar13,lpflOldProtect
                    );
    }
  }
  maxSections = maxSections + 1;
LAB_004038d5:
  uVar12 = (uint)param_3;
  if (uVar12 < 8) {
    if ((param_3 & 4) == 0) {
      if ((uVar12 != 0) && (*(undefined1 *)param_1 = *(undefined1 *)param_2, (param_3 & 2) != 0)) {
        *(undefined2 *)((longlong)param_1 + ((param_3 & 0xffffffff) - 2)) =
             *(undefined2 *)((longlong)param_2 + ((param_3 & 0xffffffff) - 2));
      }
    }
    else {
      *param_1 = *param_2;
      *(undefined4 *)((longlong)param_1 + ((param_3 & 0xffffffff) - 4)) =
           *(undefined4 *)((longlong)param_2 + ((param_3 & 0xffffffff) - 4));
    }
  }
  else {
    *(undefined8 *)((longlong)param_1 + ((param_3 & 0xffffffff) - 8)) =
         *(undefined8 *)((longlong)param_2 + ((param_3 & 0xffffffff) - 8));
    if (7 < uVar12 - 1) {
      uVar1 = 0;
      do {
        uVar10 = (ulonglong)uVar1;
        uVar1 = uVar1 + 8;
        *(undefined8 *)((longlong)param_1 + uVar10) = *(undefined8 *)((longlong)param_2 + uVar10);
      } while (uVar1 < (uVar12 - 1 & 0xfffffff8));
    }
  }
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// WARNING: Removing unreachable block (ram,0x00403b26)
// WARNING: Removing unreachable block (ram,0x00403b38)
// WARNING: Removing unreachable block (ram,0x00403a70)
// WARNING: Removing unreachable block (ram,0x00403a79)
// WARNING: Removing unreachable block (ram,0x00403aa4)
// WARNING: Removing unreachable block (ram,0x00403aa0)
// WARNING: Removing unreachable block (ram,0x00403b6d)
// WARNING: Removing unreachable block (ram,0x00403c7e)

void _pei386_runtime_relocator
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  byte bVar1;
  ushort uVar2;
  DWORD flNewProtect;
  SIZE_T dwSize;
  LPVOID lpAddress;
  longlong lVar3;
  ulonglong uVar4;
  DWORD *pDVar5;
  char *pcVar6;
  char *pcVar7;
  uint uVar8;
  int iVar9;
  longlong lVar10;
  pseudoRelocItemV2 *ppVar11;
  undefined8 auStack_80 [5];
  undefined1 auStack_58 [8];
  longlong local_50 [2];
  
  if (was_init_95174 == 0) {
    was_init_95174 = 1;
    auStack_80[0] = 0x403a12;
    uVar4 = __mingw_GetSectionCount();
    auStack_80[0] = 0x403a29;
    maxSections = 0;
    lVar3 = -((longlong)(int)uVar4 * 0x28 + 0x1eU & 0xfffffffffffffff0);
    the_secs = auStack_58 + lVar3;
    ppVar11 = pseudoRelocItemV2_ARRAY_0040657c;
    do {
      uVar8 = (uint)(byte)ppVar11->flags;
      pcVar7 = IMAGE_DOS_HEADER_00400000.e_magic + ppVar11->target;
      pcVar6 = IMAGE_DOS_HEADER_00400000.e_magic + (uint)ppVar11->sym;
      lVar10 = *(longlong *)pcVar6;
      if (uVar8 == 0x10) {
        uVar2 = *(ushort *)pcVar7;
        uVar4 = (ulonglong)uVar2;
        if ((short)uVar2 < 0) {
          uVar4 = (ulonglong)uVar2 | 0xffffffffffff0000;
        }
        local_50[0] = (uVar4 - (longlong)pcVar6) + lVar10;
        param_3 = 2;
        *(undefined8 *)((longlong)auStack_80 + lVar3) = 0x403bfd;
        __write_memory_part_0((undefined4 *)pcVar7,(undefined4 *)local_50,2,lVar10);
      }
      else if (uVar8 < 0x11) {
        if (uVar8 != 8) {
LAB_00403c6a:
          local_50[0] = 0;
                    // WARNING: Subroutine does not return
          *(undefined8 *)((longlong)auStack_80 + lVar3) = 0x403c7e;
          __report_error("  Unknown pseudo relocation bit size %d.\n",(ulonglong)uVar8,param_3,
                         lVar10);
        }
        bVar1 = *pcVar7;
        uVar4 = (ulonglong)bVar1;
        if ((char)bVar1 < '\0') {
          uVar4 = (ulonglong)bVar1 | 0xffffffffffffff00;
        }
        local_50[0] = (uVar4 - (longlong)pcVar6) + lVar10;
        param_3 = 1;
        *(undefined8 *)((longlong)auStack_80 + lVar3) = 0x403c65;
        __write_memory_part_0((undefined4 *)pcVar7,(undefined4 *)local_50,1,lVar10);
      }
      else if (uVar8 == 0x20) {
        uVar8 = *(uint *)pcVar7;
        uVar4 = (ulonglong)uVar8 | 0xffffffff00000000;
        if (-1 < (int)uVar8) {
          uVar4 = (ulonglong)uVar8;
        }
        param_3 = 4;
        local_50[0] = (uVar4 - (longlong)pcVar6) + lVar10;
        *(undefined8 *)((longlong)auStack_80 + lVar3) = 0x403c2a;
        __write_memory_part_0((undefined4 *)pcVar7,(undefined4 *)local_50,4,lVar10);
      }
      else {
        if (uVar8 != 0x40) goto LAB_00403c6a;
        param_3 = 8;
        local_50[0] = (*(longlong *)pcVar7 - (longlong)pcVar6) + lVar10;
        *(undefined8 *)((longlong)auStack_80 + lVar3) = 0x403ba8;
        __write_memory_part_0((undefined4 *)pcVar7,(undefined4 *)local_50,8,lVar10);
      }
      ppVar11 = ppVar11 + 1;
    } while (ppVar11 < (pseudoRelocItemV2 *)&__RUNTIME_PSEUDO_RELOC_LIST_END__);
    lVar10 = 0;
    iVar9 = 0;
    if (0 < maxSections) {
      do {
        pDVar5 = (DWORD *)(the_secs + lVar10);
        flNewProtect = *pDVar5;
        if (flNewProtect != 0) {
          dwSize = *(SIZE_T *)(pDVar5 + 4);
          lpAddress = *(LPVOID *)(pDVar5 + 2);
          *(undefined8 *)((longlong)auStack_80 + lVar3) = 0x403b00;
          VirtualProtect(lpAddress,dwSize,flNewProtect,(PDWORD)local_50);
        }
        iVar9 = iVar9 + 1;
        lVar10 = lVar10 + 0x28;
      } while (iVar9 < maxSections);
    }
  }
  return;
}



undefined8 _text(uint *param_1)

{
  uint uVar1;
  code *extraout_RAX;
  code *extraout_RAX_00;
  code *pcVar2;
  code *extraout_RAX_01;
  code *extraout_RAX_02;
  
  uVar1 = *param_1;
  if (uVar1 < 0xc0000092) {
    if (uVar1 < 0xc000008d) {
      if (uVar1 == 0xc0000008) {
        return 0;
      }
      if (uVar1 < 0xc0000009) {
        if (uVar1 == 0x80000002) {
          return 0;
        }
        if (uVar1 != 0xc0000005) {
          return 1;
        }
        signal(0xb);
        if (extraout_RAX == (code *)0x1) {
          signal(0xb);
          return 0;
        }
        if (extraout_RAX == (code *)0x0) {
          return 4;
        }
        (*extraout_RAX)(0xb);
        return 0;
      }
      if (uVar1 != 0xc000001d) {
        if (uVar1 == 0xc000008c) {
          return 0;
        }
        return 1;
      }
LAB_00403d52:
      signal(4);
      if (extraout_RAX_01 == (code *)0x1) {
        signal(4);
        return 0;
      }
      if (extraout_RAX_01 == (code *)0x0) {
        return 4;
      }
      (*extraout_RAX_01)(4);
      return 0;
    }
  }
  else {
    if (uVar1 == 0xc0000094) {
      signal(8);
      pcVar2 = extraout_RAX_02;
      if (extraout_RAX_02 == (code *)0x1) {
        signal(8);
        return 0;
      }
      goto LAB_00403d31;
    }
    if (0xc0000094 < uVar1) {
      if (uVar1 == 0xc0000095) {
        return 0;
      }
      if (uVar1 != 0xc0000096) {
        return 1;
      }
      goto LAB_00403d52;
    }
    if (uVar1 == 0xc0000092) {
      return 0;
    }
    if (uVar1 != 0xc0000093) {
      return 1;
    }
  }
  signal(8);
  pcVar2 = extraout_RAX_00;
  if (extraout_RAX_00 == (code *)0x1) {
    signal(8);
    _fpreset();
    return 0;
  }
LAB_00403d31:
  if (pcVar2 == (code *)0x0) {
    return 1;
  }
  (*pcVar2)(8);
  return 0;
}



int __mingw_init_ehandler(void)

{
  int iVar1;
  int iVar2;
  IMAGE_DOS_HEADER *BaseAddress;
  char *pcVar3;
  longlong lVar4;
  DWORD EntryCount;
  int *piVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined1 *puVar8;
  
  BaseAddress = _GetPEImageBase();
  iVar2 = was_here_95013;
  if ((was_here_95013 == 0) && (BaseAddress != (IMAGE_DOS_HEADER *)0x0)) {
    was_here_95013 = 1;
    pcVar3 = _FindPESectionByName(".pdata");
    if (pcVar3 == (char *)0x0) {
      lVar6 = 0;
      puVar7 = (undefined8 *)&emu_pdata;
      for (lVar4 = 0x30; lVar4 != 0; lVar4 = lVar4 + -1) {
        *puVar7 = 0;
        puVar7 = puVar7 + 1;
      }
      puVar7 = (undefined8 *)&emu_xdata;
      for (lVar4 = 0x20; lVar4 != 0; lVar4 = lVar4 + -1) {
        *puVar7 = 0;
        puVar7 = puVar7 + 1;
      }
      piVar5 = &emu_pdata;
      puVar8 = &emu_xdata;
      do {
        lVar4 = _FindPESectionExec(lVar6);
        if (lVar4 == 0) {
          EntryCount = (DWORD)lVar6;
          if (lVar6 != 0) goto LAB_00403f00;
          goto LAB_00403e6c;
        }
        *puVar8 = 9;
        lVar6 = lVar6 + 1;
        *(int *)(puVar8 + 4) = 0x403c90 - (int)BaseAddress;
        iVar2 = *(int *)(lVar4 + 0xc);
        *piVar5 = iVar2;
        iVar1 = *(int *)(lVar4 + 8);
        piVar5[2] = (int)puVar8 - (int)BaseAddress;
        piVar5[1] = iVar2 + iVar1;
        piVar5 = piVar5 + 3;
        puVar8 = puVar8 + 8;
      } while (lVar6 != 0x20);
      EntryCount = 0x20;
LAB_00403f00:
      RtlAddFunctionTable((PRUNTIME_FUNCTION)&emu_pdata,EntryCount,(DWORD64)BaseAddress);
    }
LAB_00403e6c:
    iVar2 = 1;
  }
  return iVar2;
}



undefined8 _gnu_exception_handler(undefined8 *param_1)

{
  uint uVar1;
  code *extraout_RAX;
  undefined8 uVar2;
  code *extraout_RAX_00;
  code *pcVar3;
  code *extraout_RAX_01;
  code *extraout_RAX_02;
  
  uVar1 = *(uint *)*param_1;
  if (((uVar1 & 0x20ffffff) == 0x20474343) && ((((uint *)*param_1)[1] & 1) == 0)) {
    return 0xffffffff;
  }
  if (uVar1 < 0xc0000092) {
    if (0xc000008c < uVar1) {
LAB_00403fcb:
      signal(8);
      pcVar3 = extraout_RAX_00;
      if (extraout_RAX_00 == (code *)0x1) {
        signal(8);
        _fpreset();
        return 0xffffffff;
      }
LAB_00403fe1:
      if (pcVar3 != (code *)0x0) {
        (*pcVar3)(8);
        return 0xffffffff;
      }
      goto LAB_00403f91;
    }
    if (uVar1 == 0xc0000008) {
      return 0xffffffff;
    }
    if (uVar1 < 0xc0000009) {
      if (uVar1 == 0x80000002) {
        return 0xffffffff;
      }
      if (uVar1 == 0xc0000005) {
        signal(0xb);
        if (extraout_RAX == (code *)0x1) {
          signal(0xb);
          return 0xffffffff;
        }
        if (extraout_RAX != (code *)0x0) {
          (*extraout_RAX)(0xb);
          return 0xffffffff;
        }
      }
      goto LAB_00403f91;
    }
    if (uVar1 != 0xc000001d) {
      if (uVar1 == 0xc000008c) {
        return 0xffffffff;
      }
      goto LAB_00403f91;
    }
  }
  else {
    if (uVar1 == 0xc0000094) {
      signal(8);
      pcVar3 = extraout_RAX_02;
      if (extraout_RAX_02 == (code *)0x1) {
        signal(8);
        return 0xffffffff;
      }
      goto LAB_00403fe1;
    }
    if (uVar1 < 0xc0000095) {
      if (uVar1 == 0xc0000092) {
        return 0xffffffff;
      }
      if (uVar1 != 0xc0000093) goto LAB_00403f91;
      goto LAB_00403fcb;
    }
    if (uVar1 == 0xc0000095) {
      return 0xffffffff;
    }
    if (uVar1 != 0xc0000096) goto LAB_00403f91;
  }
  signal(4);
  if (extraout_RAX_01 == (code *)0x1) {
    signal(4);
    return 0xffffffff;
  }
  if (extraout_RAX_01 != (code *)0x0) {
    (*extraout_RAX_01)(4);
    return 0xffffffff;
  }
LAB_00403f91:
  if (__mingw_oldexcpt_handler == (code *)0x0) {
    return 0;
  }
                    // WARNING: Could not recover jumptable at 0x00403fa9. Too many branches
                    // WARNING: Treating indirect jump as call
  uVar2 = (*__mingw_oldexcpt_handler)(param_1);
  return uVar2;
}



void __mingwthr_run_key_dtors_part_0(void)

{
  DWORD *pDVar1;
  DWORD DVar2;
  LPVOID pvVar3;
  
  EnterCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
  for (pDVar1 = key_dtor_list; pDVar1 != (DWORD *)0x0; pDVar1 = *(DWORD **)(pDVar1 + 4)) {
    pvVar3 = TlsGetValue(*pDVar1);
    DVar2 = GetLastError();
    if ((DVar2 == 0) && (pvVar3 != (LPVOID)0x0)) {
      (**(code **)(pDVar1 + 2))(pvVar3);
    }
  }
                    // WARNING: Could not recover jumptable at 0x00404173. Too many branches
                    // WARNING: Treating indirect jump as call
  LeaveCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
  return;
}



undefined8 ___w64_mingwthr_add_key_dtor(undefined4 param_1,undefined8 param_2)

{
  undefined4 *puVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if (__mingwthr_cs_init != 0) {
    puVar1 = calloc(1,0x18);
    if (puVar1 != (undefined4 *)0x0) {
      *puVar1 = param_1;
      *(undefined8 *)(puVar1 + 2) = param_2;
      EnterCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
      *(undefined4 **)(puVar1 + 4) = key_dtor_list;
      key_dtor_list = puVar1;
      LeaveCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
      return 0;
    }
    uVar2 = 0xffffffff;
  }
  return uVar2;
}



undefined8 ___w64_mingwthr_remove_key_dtor(int param_1)

{
  int *piVar1;
  int *_Memory;
  
  if (__mingwthr_cs_init == 0) {
    return 0;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
  if (key_dtor_list != (int *)0x0) {
    piVar1 = key_dtor_list;
    if (param_1 == *key_dtor_list) {
      _Memory = key_dtor_list;
      key_dtor_list = *(int **)(key_dtor_list + 4);
LAB_00404278:
      free(_Memory);
      LeaveCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
      return 0;
    }
    while (_Memory = *(int **)(piVar1 + 4), _Memory != (int *)0x0) {
      if (*_Memory == param_1) {
        *(undefined8 *)(piVar1 + 4) = *(undefined8 *)(_Memory + 4);
        goto LAB_00404278;
      }
      piVar1 = _Memory;
    }
  }
  LeaveCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
  return 0;
}



undefined8 __mingw_TLScallback(undefined8 param_1,int param_2)

{
  void *pvVar1;
  void *_Memory;
  
  if (param_2 == 1) {
    if (__mingwthr_cs_init == 0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
    }
    __mingwthr_cs_init = 1;
    return 1;
  }
  if (param_2 == 0) {
    if (__mingwthr_cs_init != 0) {
      __mingwthr_run_key_dtors_part_0();
    }
    if (__mingwthr_cs_init == 1) {
      __mingwthr_cs_init = 1;
      _Memory = key_dtor_list;
      while (_Memory != (void *)0x0) {
        pvVar1 = *(void **)((longlong)_Memory + 0x10);
        free(_Memory);
        _Memory = pvVar1;
      }
      key_dtor_list = (void *)0x0;
      __mingwthr_cs_init = 0;
      DeleteCriticalSection((LPCRITICAL_SECTION)&__mingwthr_cs);
    }
  }
  else if (param_2 == 2) {
    _fpreset();
  }
  else if ((param_2 == 3) && (__mingwthr_cs_init != 0)) {
    __mingwthr_run_key_dtors_part_0();
  }
  return 1;
}



bool _text(longlong param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + *(int *)(param_1 + 0x3c));
  if (*piVar1 == 0x4550) {
    return (short)piVar1[6] == 0x20b;
  }
  return false;
}



BOOL __cdecl _ValidateImageBase(PBYTE pImageBase)

{
  bool bVar1;
  undefined7 extraout_var;
  
  if (*(short *)pImageBase == 0x5a4d) {
    bVar1 = _text((longlong)pImageBase);
    return (BOOL)CONCAT71(extraout_var,bVar1);
  }
  return 0;
}



PIMAGE_SECTION_HEADER __cdecl _FindPESection(PBYTE pImageBase,DWORD_PTR rva)

{
  PIMAGE_SECTION_HEADER p_Var1;
  int iVar2;
  PIMAGE_SECTION_HEADER p_Var3;
  
  iVar2 = *(int *)(pImageBase + 0x3c);
  p_Var3 = (PIMAGE_SECTION_HEADER)
           (pImageBase +
           (ulonglong)*(ushort *)(pImageBase + (longlong)iVar2 + 0x14) + (longlong)iVar2 + 0x18);
  if (*(ushort *)(pImageBase + (longlong)iVar2 + 6) != 0) {
    p_Var1 = p_Var3 + (ulonglong)(*(ushort *)(pImageBase + (longlong)iVar2 + 6) - 1) + 1;
    do {
      if ((p_Var3->VirtualAddress <= rva) &&
         (rva < p_Var3->VirtualAddress + (p_Var3->Misc).PhysicalAddress)) {
        return p_Var3;
      }
      p_Var3 = p_Var3 + 1;
    } while (p_Var3 != p_Var1);
  }
  return (PIMAGE_SECTION_HEADER)0x0;
}



char * _FindPESectionByName(char *param_1)

{
  char *pcVar1;
  dword dVar2;
  bool bVar3;
  int iVar4;
  size_t sVar5;
  undefined7 extraout_var;
  IMAGE_DOS_HEADER *pIVar6;
  char *_Str1;
  
  sVar5 = strlen(param_1);
  if (sVar5 < 9) {
    pIVar6 = &IMAGE_DOS_HEADER_00400000;
    bVar3 = _text((longlong)&IMAGE_DOS_HEADER_00400000);
    if ((int)CONCAT71(extraout_var,bVar3) != 0) {
      dVar2 = pIVar6->e_lfanew;
      _Str1 = (char *)((longlong)pIVar6->e_res_4_ +
                      (ulonglong)*(ushort *)((longlong)pIVar6->e_res_4_ + (longlong)(int)dVar2 + -8)
                      + (longlong)(int)dVar2 + -4);
      if (*(ushort *)(pIVar6->e_magic + (longlong)(int)dVar2 + 6) != 0) {
        pcVar1 = _Str1 + (ulonglong)(*(ushort *)(pIVar6->e_magic + (longlong)(int)dVar2 + 6) - 1) *
                         0x28 + 0x28;
        do {
          iVar4 = strncmp(_Str1,param_1,8);
          if (iVar4 == 0) {
            return _Str1;
          }
          _Str1 = _Str1 + 0x28;
        } while (_Str1 != pcVar1);
      }
    }
  }
  return (char *)0x0;
}



longlong __mingw_GetSectionForAddress(longlong param_1)

{
  longlong lVar1;
  dword dVar2;
  bool bVar3;
  undefined7 extraout_var;
  longlong lVar4;
  IMAGE_DOS_HEADER *pIVar5;
  
  pIVar5 = &IMAGE_DOS_HEADER_00400000;
  bVar3 = _text((longlong)&IMAGE_DOS_HEADER_00400000);
  if ((int)CONCAT71(extraout_var,bVar3) != 0) {
    dVar2 = pIVar5->e_lfanew;
    lVar4 = (longlong)pIVar5->e_res_4_ +
            (ulonglong)*(ushort *)((longlong)pIVar5->e_res_4_ + (longlong)(int)dVar2 + -8) +
            (longlong)(int)dVar2 + -4;
    if (*(ushort *)(pIVar5->e_magic + (longlong)(int)dVar2 + 6) != 0) {
      lVar1 = lVar4 + (ulonglong)(*(ushort *)(pIVar5->e_magic + (longlong)(int)dVar2 + 6) - 1) *
                      0x28 + 0x28;
      do {
        if (((ulonglong)*(uint *)(lVar4 + 0xc) <= (ulonglong)(param_1 - (longlong)pIVar5)) &&
           ((ulonglong)(param_1 - (longlong)pIVar5) <
            (ulonglong)(*(uint *)(lVar4 + 0xc) + *(int *)(lVar4 + 8)))) {
          return lVar4;
        }
        lVar4 = lVar4 + 0x28;
      } while (lVar4 != lVar1);
    }
  }
  return 0;
}



ulonglong __mingw_GetSectionCount(void)

{
  bool bVar1;
  undefined7 extraout_var;
  IMAGE_DOS_HEADER *pIVar2;
  ulonglong uVar3;
  
  pIVar2 = &IMAGE_DOS_HEADER_00400000;
  uVar3 = 0;
  bVar1 = _text((longlong)&IMAGE_DOS_HEADER_00400000);
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    return uVar3 & 0xffffffff;
  }
  return (ulonglong)*(ushort *)(pIVar2->e_magic + (longlong)(int)pIVar2->e_lfanew + 6);
}



longlong _FindPESectionExec(longlong param_1)

{
  longlong lVar1;
  dword dVar2;
  bool bVar3;
  undefined7 extraout_var;
  longlong lVar4;
  IMAGE_DOS_HEADER *pIVar5;
  
  pIVar5 = &IMAGE_DOS_HEADER_00400000;
  bVar3 = _text((longlong)&IMAGE_DOS_HEADER_00400000);
  if ((int)CONCAT71(extraout_var,bVar3) != 0) {
    dVar2 = pIVar5->e_lfanew;
    lVar4 = (longlong)pIVar5->e_res_4_ +
            (ulonglong)*(ushort *)((longlong)pIVar5->e_res_4_ + (longlong)(int)dVar2 + -8) +
            (longlong)(int)dVar2 + -4;
    if (*(ushort *)(pIVar5->e_magic + (longlong)(int)dVar2 + 6) != 0) {
      lVar1 = lVar4 + (ulonglong)(*(ushort *)(pIVar5->e_magic + (longlong)(int)dVar2 + 6) - 1) *
                      0x28 + 0x28;
      do {
        if ((*(byte *)(lVar4 + 0x27) & 0x20) != 0) {
          if (param_1 == 0) {
            return lVar4;
          }
          param_1 = param_1 + -1;
        }
        lVar4 = lVar4 + 0x28;
      } while (lVar4 != lVar1);
    }
  }
  return 0;
}



// WARNING: Removing unreachable block (ram,0x00404600)

IMAGE_DOS_HEADER * _GetPEImageBase(void)

{
  bool bVar1;
  undefined7 extraout_var;
  IMAGE_DOS_HEADER *pIVar2;
  IMAGE_DOS_HEADER *pIVar3;
  
  pIVar3 = &IMAGE_DOS_HEADER_00400000;
  bVar1 = _text((longlong)&IMAGE_DOS_HEADER_00400000);
  pIVar2 = (IMAGE_DOS_HEADER *)0x0;
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    pIVar2 = pIVar3;
  }
  return pIVar2;
}



BOOL __cdecl _IsNonwritableInCurrentImage(PBYTE pTarget)

{
  longlong lVar1;
  dword dVar2;
  bool bVar3;
  undefined7 extraout_var;
  longlong lVar4;
  IMAGE_DOS_HEADER *pIVar5;
  
  pIVar5 = &IMAGE_DOS_HEADER_00400000;
  bVar3 = _text((longlong)&IMAGE_DOS_HEADER_00400000);
  if ((int)CONCAT71(extraout_var,bVar3) == 0) {
    return 0;
  }
  dVar2 = pIVar5->e_lfanew;
  lVar4 = (longlong)pIVar5->e_res_4_ +
          (ulonglong)*(ushort *)((longlong)pIVar5->e_res_4_ + (longlong)(int)dVar2 + -8) +
          (longlong)(int)dVar2 + -4;
  if (*(ushort *)(pIVar5->e_magic + (longlong)(int)dVar2 + 6) != 0) {
    lVar1 = lVar4 + (ulonglong)(*(ushort *)(pIVar5->e_magic + (longlong)(int)dVar2 + 6) - 1) * 0x28
                    + 0x28;
    do {
      if (((ulonglong)*(uint *)(lVar4 + 0xc) <= (ulonglong)((longlong)pTarget - (longlong)pIVar5))
         && ((ulonglong)((longlong)pTarget - (longlong)pIVar5) <
             (ulonglong)(*(uint *)(lVar4 + 0xc) + *(int *)(lVar4 + 8)))) {
        return ~*(uint *)(lVar4 + 0x24) >> 0x1f;
      }
      lVar4 = lVar4 + 0x28;
    } while (lVar4 != lVar1);
  }
  return 0;
}



char * __mingw_enum_import_library_names(uint param_1)

{
  longlong lVar1;
  dword dVar2;
  uint uVar3;
  bool bVar4;
  undefined7 extraout_var;
  longlong lVar5;
  ulonglong uVar6;
  word *pwVar7;
  ulonglong uVar8;
  IMAGE_DOS_HEADER *pIVar9;
  
  pIVar9 = &IMAGE_DOS_HEADER_00400000;
  uVar8 = (ulonglong)param_1;
  bVar4 = _text((longlong)&IMAGE_DOS_HEADER_00400000);
  if ((int)CONCAT71(extraout_var,bVar4) != 0) {
    dVar2 = pIVar9->e_lfanew;
    uVar3 = *(uint *)((longlong)pIVar9[1].e_res_4_ + (longlong)(int)dVar2 + -0xc);
    uVar6 = (ulonglong)uVar3;
    if (uVar3 != 0) {
      lVar5 = (longlong)pIVar9->e_res_4_ +
              (ulonglong)*(ushort *)((longlong)pIVar9->e_res_4_ + (longlong)(int)dVar2 + -8) +
              (longlong)(int)dVar2 + -4;
      if (*(ushort *)(pIVar9->e_magic + (longlong)(int)dVar2 + 6) != 0) {
        lVar1 = lVar5 + (ulonglong)(*(ushort *)(pIVar9->e_magic + (longlong)(int)dVar2 + 6) - 1) *
                        0x28 + 0x28;
        do {
          if ((*(uint *)(lVar5 + 0xc) <= uVar6) &&
             (uVar6 < *(uint *)(lVar5 + 0xc) + *(int *)(lVar5 + 8))) {
            pwVar7 = (word *)(pIVar9->e_magic + uVar6);
            if (pwVar7 == (word *)0x0) {
              return (char *)0x0;
            }
            for (; (*(int *)(pwVar7 + 2) != 0 || (*(int *)(pwVar7 + 6) != 0)); pwVar7 = pwVar7 + 10)
            {
              if ((int)uVar8 < 1) {
                return pIVar9->e_magic + *(uint *)(pwVar7 + 6);
              }
              uVar8 = (ulonglong)((int)uVar8 - 1);
            }
            return (char *)0x0;
          }
          lVar5 = lVar5 + 0x28;
        } while (lVar5 != lVar1);
      }
    }
  }
  return (char *)0x0;
}



// WARNING: This is an inlined function

ulonglong ___chkstk_ms(void)

{
  ulonglong in_RAX;
  ulonglong uVar1;
  undefined8 *puVar2;
  undefined8 local_res8 [4];
  
  puVar2 = local_res8;
  uVar1 = in_RAX;
  if (0xfff < in_RAX) {
    do {
      puVar2 = puVar2 + -0x200;
      *puVar2 = *puVar2;
      uVar1 = uVar1 - 0x1000;
    } while (0x1000 < uVar1);
  }
  *(undefined8 *)((longlong)puVar2 - uVar1) = *(undefined8 *)((longlong)puVar2 - uVar1);
  return in_RAX;
}



int __cdecl vfprintf(FILE *_File,char *_Format,va_list _ArgList)

{
  int iVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047b0. Too many branches
                    // WARNING: Treating indirect jump as call
  iVar1 = vfprintf(_File,_Format,_ArgList);
  return iVar1;
}



int __cdecl strncmp(char *_Str1,char *_Str2,size_t _MaxCount)

{
  int iVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047b8. Too many branches
                    // WARNING: Treating indirect jump as call
  iVar1 = strncmp(_Str1,_Str2,_MaxCount);
  return iVar1;
}



size_t __cdecl strlen(char *_Str)

{
  size_t sVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047c0. Too many branches
                    // WARNING: Treating indirect jump as call
  sVar1 = strlen(_Str);
  return sVar1;
}



char * __cdecl strcpy(char *_Dest,char *_Source)

{
  char *pcVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047c8. Too many branches
                    // WARNING: Treating indirect jump as call
  pcVar1 = strcpy(_Dest,_Source);
  return pcVar1;
}



char * __cdecl strchr(char *_Str,int _Val)

{
  char *pcVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047d0. Too many branches
                    // WARNING: Treating indirect jump as call
  pcVar1 = strchr(_Str,_Val);
  return pcVar1;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

void signal(int param_1)

{
                    // WARNING: Could not recover jumptable at 0x004047d8. Too many branches
                    // WARNING: Treating indirect jump as call
  signal(param_1);
  return;
}



int __cdecl puts(char *_Str)

{
  int iVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047e0. Too many branches
                    // WARNING: Treating indirect jump as call
  iVar1 = puts(_Str);
  return iVar1;
}



void * __cdecl memset(void *_Dst,int _Val,size_t _Size)

{
  void *pvVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047e8. Too many branches
                    // WARNING: Treating indirect jump as call
  pvVar1 = memset(_Dst,_Val,_Size);
  return pvVar1;
}



void * __cdecl memcpy(void *_Dst,void *_Src,size_t _Size)

{
  void *pvVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047f0. Too many branches
                    // WARNING: Treating indirect jump as call
  pvVar1 = memcpy(_Dst,_Src,_Size);
  return pvVar1;
}



void * __cdecl malloc(size_t _Size)

{
  void *pvVar1;
  
                    // WARNING: Could not recover jumptable at 0x004047f8. Too many branches
                    // WARNING: Treating indirect jump as call
  pvVar1 = malloc(_Size);
  return pvVar1;
}



double __cdecl log10(double _X)

{
  double dVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404800. Too many branches
                    // WARNING: Treating indirect jump as call
  dVar1 = log10(_X);
  return dVar1;
}



size_t __cdecl fwrite(void *_Str,size_t _Size,size_t _Count,FILE *_File)

{
  size_t sVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404808. Too many branches
                    // WARNING: Treating indirect jump as call
  sVar1 = fwrite(_Str,_Size,_Count,_File);
  return sVar1;
}



void __cdecl free(void *_Memory)

{
                    // WARNING: Could not recover jumptable at 0x00404810. Too many branches
                    // WARNING: Treating indirect jump as call
  free(_Memory);
  return;
}



int __cdecl fprintf(FILE *_File,char *_Format,...)

{
  int iVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404818. Too many branches
                    // WARNING: Treating indirect jump as call
  iVar1 = fprintf(_File,_Format);
  return iVar1;
}



void __cdecl exit(int _Code)

{
                    // WARNING: Could not recover jumptable at 0x00404820. Too many branches
                    // WARNING: Subroutine does not return
                    // WARNING: Treating indirect jump as call
  exit(_Code);
  return;
}



void * __cdecl calloc(size_t _Count,size_t _Size)

{
  void *pvVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404828. Too many branches
                    // WARNING: Treating indirect jump as call
  pvVar1 = calloc(_Count,_Size);
  return pvVar1;
}



int __cdecl atoi(char *_Str)

{
  int iVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404830. Too many branches
                    // WARNING: Treating indirect jump as call
  iVar1 = atoi(_Str);
  return iVar1;
}



void __cdecl abort(void)

{
                    // WARNING: Could not recover jumptable at 0x00404838. Too many branches
                    // WARNING: Subroutine does not return
                    // WARNING: Treating indirect jump as call
  abort();
  return;
}



_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  _onexit_t p_Var1;
  
                    // WARNING: Could not recover jumptable at 0x00404840. Too many branches
                    // WARNING: Treating indirect jump as call
  p_Var1 = _onexit(_Func);
  return p_Var1;
}



void _initterm(void)

{
                    // WARNING: Could not recover jumptable at 0x00404848. Too many branches
                    // WARNING: Treating indirect jump as call
  _initterm();
  return;
}



void __cdecl _cexit(void)

{
                    // WARNING: Could not recover jumptable at 0x00404850. Too many branches
                    // WARNING: Treating indirect jump as call
  _cexit();
  return;
}



void __cdecl _amsg_exit(int param_1)

{
                    // WARNING: Could not recover jumptable at 0x00404858. Too many branches
                    // WARNING: Treating indirect jump as call
  _amsg_exit(param_1);
  return;
}



void __setusermatherr(void)

{
                    // WARNING: Could not recover jumptable at 0x00404860. Too many branches
                    // WARNING: Treating indirect jump as call
  __setusermatherr();
  return;
}



void __cdecl __set_app_type(int param_1)

{
                    // WARNING: Could not recover jumptable at 0x00404868. Too many branches
                    // WARNING: Treating indirect jump as call
  __set_app_type(param_1);
  return;
}



void __getmainargs(void)

{
                    // WARNING: Could not recover jumptable at 0x00404878. Too many branches
                    // WARNING: Treating indirect jump as call
  __getmainargs();
  return;
}



// WARNING: Unknown calling convention -- yet parameter storage is locked

EXCEPTION_DISPOSITION
__C_specific_handler
          (_EXCEPTION_RECORD *ExceptionRecord,void *EstablisherFrame,_CONTEXT *ContextRecord,
          _DISPATCHER_CONTEXT *DispatcherContext)

{
  EXCEPTION_DISPOSITION EVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404880. Too many branches
                    // WARNING: Treating indirect jump as call
  EVar1 = __C_specific_handler(ExceptionRecord,EstablisherFrame,ContextRecord,DispatcherContext);
  return EVar1;
}



FILE * __acrt_iob_func(uint param_1)

{
  FILE *pFVar1;
  
  pFVar1 = __iob_func();
  return pFVar1 + param_1;
}



_invalid_parameter_handler __cdecl mingw_get_invalid_parameter_handler(void)

{
  return handler;
}



_invalid_parameter_handler __cdecl
mingw_set_invalid_parameter_handler(_invalid_parameter_handler _Handler)

{
  _invalid_parameter_handler p_Var1;
  
  p_Var1 = handler;
  LOCK();
  handler = _Handler;
  UNLOCK();
  return p_Var1;
}



undefined * __p__acmdln(void)

{
  return _acmdln_exref;
}



undefined * __p__fmode(void)

{
  return _fmode_exref;
}



FILE * __cdecl __iob_func(void)

{
  FILE *pFVar1;
  
                    // WARNING: Could not recover jumptable at 0x004048f0. Too many branches
                    // WARNING: Treating indirect jump as call
  pFVar1 = __iob_func();
  return pFVar1;
}



SIZE_T __stdcall VirtualQuery(LPCVOID lpAddress,PMEMORY_BASIC_INFORMATION lpBuffer,SIZE_T dwLength)

{
  SIZE_T SVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404900. Too many branches
                    // WARNING: Treating indirect jump as call
  SVar1 = VirtualQuery(lpAddress,lpBuffer,dwLength);
  return SVar1;
}



BOOL __stdcall
VirtualProtect(LPVOID lpAddress,SIZE_T dwSize,DWORD flNewProtect,PDWORD lpflOldProtect)

{
  BOOL BVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404908. Too many branches
                    // WARNING: Treating indirect jump as call
  BVar1 = VirtualProtect(lpAddress,dwSize,flNewProtect,lpflOldProtect);
  return BVar1;
}



LONG __stdcall UnhandledExceptionFilter(_EXCEPTION_POINTERS *ExceptionInfo)

{
  LONG LVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404910. Too many branches
                    // WARNING: Treating indirect jump as call
  LVar1 = UnhandledExceptionFilter(ExceptionInfo);
  return LVar1;
}



LPVOID __stdcall TlsGetValue(DWORD dwTlsIndex)

{
  LPVOID pvVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404918. Too many branches
                    // WARNING: Treating indirect jump as call
  pvVar1 = TlsGetValue(dwTlsIndex);
  return pvVar1;
}



BOOL __stdcall TerminateProcess(HANDLE hProcess,UINT uExitCode)

{
  BOOL BVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404920. Too many branches
                    // WARNING: Treating indirect jump as call
  BVar1 = TerminateProcess(hProcess,uExitCode);
  return BVar1;
}



void __stdcall Sleep(DWORD dwMilliseconds)

{
                    // WARNING: Could not recover jumptable at 0x00404928. Too many branches
                    // WARNING: Treating indirect jump as call
  Sleep(dwMilliseconds);
  return;
}



LPTOP_LEVEL_EXCEPTION_FILTER __stdcall
SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter)

{
  LPTOP_LEVEL_EXCEPTION_FILTER pPVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404930. Too many branches
                    // WARNING: Treating indirect jump as call
  pPVar1 = SetUnhandledExceptionFilter(lpTopLevelExceptionFilter);
  return pPVar1;
}



PEXCEPTION_ROUTINE __stdcall
RtlVirtualUnwind(DWORD HandlerType,DWORD64 ImageBase,DWORD64 ControlPc,
                PRUNTIME_FUNCTION FunctionEntry,PCONTEXT ContextRecord,PVOID *HandlerData,
                PDWORD64 EstablisherFrame,PKNONVOLATILE_CONTEXT_POINTERS ContextPointers)

{
  PEXCEPTION_ROUTINE puVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404938. Too many branches
                    // WARNING: Treating indirect jump as call
  puVar1 = RtlVirtualUnwind(HandlerType,ImageBase,ControlPc,FunctionEntry,ContextRecord,HandlerData,
                            EstablisherFrame,ContextPointers);
  return puVar1;
}



PRUNTIME_FUNCTION __stdcall
RtlLookupFunctionEntry(DWORD64 ControlPc,PDWORD64 ImageBase,PUNWIND_HISTORY_TABLE HistoryTable)

{
  PRUNTIME_FUNCTION p_Var1;
  
                    // WARNING: Could not recover jumptable at 0x00404940. Too many branches
                    // WARNING: Treating indirect jump as call
  p_Var1 = RtlLookupFunctionEntry(ControlPc,ImageBase,HistoryTable);
  return p_Var1;
}



BOOLEAN __cdecl
RtlAddFunctionTable(PRUNTIME_FUNCTION FunctionTable,DWORD EntryCount,DWORD64 BaseAddress)

{
  BOOLEAN BVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404950. Too many branches
                    // WARNING: Treating indirect jump as call
  BVar1 = RtlAddFunctionTable(FunctionTable,EntryCount,BaseAddress);
  return BVar1;
}



BOOL __stdcall QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount)

{
  BOOL BVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404958. Too many branches
                    // WARNING: Treating indirect jump as call
  BVar1 = QueryPerformanceCounter(lpPerformanceCount);
  return BVar1;
}



void __stdcall LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    // WARNING: Could not recover jumptable at 0x00404960. Too many branches
                    // WARNING: Treating indirect jump as call
  LeaveCriticalSection(lpCriticalSection);
  return;
}



void __stdcall InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    // WARNING: Could not recover jumptable at 0x00404968. Too many branches
                    // WARNING: Treating indirect jump as call
  InitializeCriticalSection(lpCriticalSection);
  return;
}



DWORD __stdcall GetTickCount(void)

{
  DWORD DVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404970. Too many branches
                    // WARNING: Treating indirect jump as call
  DVar1 = GetTickCount();
  return DVar1;
}



void __stdcall GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime)

{
                    // WARNING: Could not recover jumptable at 0x00404978. Too many branches
                    // WARNING: Treating indirect jump as call
  GetSystemTimeAsFileTime(lpSystemTimeAsFileTime);
  return;
}



void __stdcall GetStartupInfoA(LPSTARTUPINFOA lpStartupInfo)

{
                    // WARNING: Could not recover jumptable at 0x00404980. Too many branches
                    // WARNING: Treating indirect jump as call
  GetStartupInfoA(lpStartupInfo);
  return;
}



DWORD __stdcall GetLastError(void)

{
  DWORD DVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404988. Too many branches
                    // WARNING: Treating indirect jump as call
  DVar1 = GetLastError();
  return DVar1;
}



DWORD __stdcall GetCurrentThreadId(void)

{
  DWORD DVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404990. Too many branches
                    // WARNING: Treating indirect jump as call
  DVar1 = GetCurrentThreadId();
  return DVar1;
}



DWORD __stdcall GetCurrentProcessId(void)

{
  DWORD DVar1;
  
                    // WARNING: Could not recover jumptable at 0x00404998. Too many branches
                    // WARNING: Treating indirect jump as call
  DVar1 = GetCurrentProcessId();
  return DVar1;
}



HANDLE __stdcall GetCurrentProcess(void)

{
  HANDLE pvVar1;
  
                    // WARNING: Could not recover jumptable at 0x004049a0. Too many branches
                    // WARNING: Treating indirect jump as call
  pvVar1 = GetCurrentProcess();
  return pvVar1;
}



void __stdcall EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    // WARNING: Could not recover jumptable at 0x004049a8. Too many branches
                    // WARNING: Treating indirect jump as call
  EnterCriticalSection(lpCriticalSection);
  return;
}



void __stdcall DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection)

{
                    // WARNING: Could not recover jumptable at 0x004049b0. Too many branches
                    // WARNING: Treating indirect jump as call
  DeleteCriticalSection(lpCriticalSection);
  return;
}



double _text__ZSt5log10IiEN9__gnu_cxx11__enable_ifIXsrSt12__is_integerIT_E7__valueEdE6__typeES3_
                 (int param_1)

{
  double dVar1;
  
  dVar1 = log10((double)param_1);
  return dVar1;
}



void __report_error(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  FILE *pFVar1;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  pFVar1 = __acrt_iob_func(2);
  fwrite("Mingw-w64 runtime failure:\n",1,0x1b,pFVar1);
  pFVar1 = __acrt_iob_func(2);
  vfprintf(pFVar1,param_1,(va_list)&local_res10);
                    // WARNING: Subroutine does not return
  abort();
}



void register_frame_ctor(void)

{
  atexit(__gcc_deregister_frame);
  return;
}


