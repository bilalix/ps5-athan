# Source from another project script after setting ROOT to the repository root.
export LLVM_CONFIG="$ROOT/.local/llvm/usr/lib/llvm-18/bin/llvm-config"
export PS5_PAYLOAD_SDK="$ROOT/.local/ps5-payload-sdk"
export LD_LIBRARY_PATH="$ROOT/.local/llvm/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
