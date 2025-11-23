#!/bin/bash

# C++ 多模块项目构建脚本
# 对比静态链接 vs 动态链接的差异

set -e  # 遇到错误立即退出

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 项目根目录
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${PROJECT_ROOT}/build"

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}C++ 多模块项目构建脚本${NC}"
echo -e "${BLUE}========================================${NC}"

# 清理之前的构建产物
echo -e "\n${YELLOW}[1/5] 清理构建目录...${NC}"
rm -rf "${BUILD_DIR}"
mkdir -p "${BUILD_DIR}"/{static,dynamic}

# 编译静态链接版本
echo -e "\n${YELLOW}[2/5] 编译静态链接版本...${NC}"
echo "  - 使用 CMake 构建静态库和应用"
cd "${BUILD_DIR}/static"
cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=OFF "${PROJECT_ROOT}"
cmake --build . --config Release
echo -e "${GREEN}  ✓ 静态链接版本编译完成${NC}"

# 编译动态链接版本
echo -e "\n${YELLOW}[3/5] 编译动态链接版本...${NC}"
echo "  - 使用 CMake 构建动态库和应用"
cd "${BUILD_DIR}/dynamic"
cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON "${PROJECT_ROOT}"
cmake --build . --config Release
echo -e "${GREEN}  ✓ 动态链接版本编译完成${NC}"

# 检测操作系统
OS_TYPE=$(uname)
if [ "$OS_TYPE" = "Darwin" ]; then
    LIB_EXT="dylib"
    echo -e "\n  - 检测到 macOS，动态库扩展名: .dylib"
else
    LIB_EXT="so"
    echo -e "\n  - 检测到 Linux，动态库扩展名: .so"
fi

# 创建运行脚本
echo -e "\n${YELLOW}[4/5] 创建运行脚本...${NC}"

# 静态链接应用运行脚本
cat > "${BUILD_DIR}/static/run.sh" << 'EOF'
#!/bin/bash
cd "$(dirname "$0")"
./bin/static-app
EOF
chmod +x "${BUILD_DIR}/static/run.sh"
echo -e "${GREEN}  ✓ 静态链接运行脚本创建完成${NC}"

# 动态链接应用运行脚本
cat > "${BUILD_DIR}/dynamic/run.sh" << 'EOF'
#!/bin/bash
cd "$(dirname "$0")"
# 设置动态库搜索路径
export DYLD_LIBRARY_PATH="$(pwd)/lib:${DYLD_LIBRARY_PATH}"
export LD_LIBRARY_PATH="$(pwd)/lib:${LD_LIBRARY_PATH}"
./bin/dynamic-app
EOF
chmod +x "${BUILD_DIR}/dynamic/run.sh"
echo -e "${GREEN}  ✓ 动态链接运行脚本创建完成${NC}"

# 显示文件大小统计
echo -e "\n${YELLOW}[5/5] 文件大小统计${NC}"
echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}文件大小对比${NC}"
echo -e "${BLUE}========================================${NC}"

echo -e "\n${YELLOW}静态链接版本:${NC}"
STATIC_TOTAL=0
if [ -f "${BUILD_DIR}/static/bin/static-app" ]; then
    STATIC_SIZE=$(stat -f%z "${BUILD_DIR}/static/bin/static-app" 2>/dev/null || stat -c%s "${BUILD_DIR}/static/bin/static-app" 2>/dev/null)
    STATIC_SIZE_H=$(ls -lh "${BUILD_DIR}/static/bin/static-app" | awk '{print $5}')
    echo "  static-app: ${STATIC_SIZE_H} (${STATIC_SIZE} bytes)"
    STATIC_TOTAL=$STATIC_SIZE
    STATIC_TOTAL_H=$STATIC_SIZE_H
fi

echo -e "\n${YELLOW}动态链接版本:${NC}"
DYNAMIC_TOTAL=0
if [ -f "${BUILD_DIR}/dynamic/bin/dynamic-app" ]; then
    APP_SIZE=$(stat -f%z "${BUILD_DIR}/dynamic/bin/dynamic-app" 2>/dev/null || stat -c%s "${BUILD_DIR}/dynamic/bin/dynamic-app" 2>/dev/null)
    APP_SIZE_H=$(ls -lh "${BUILD_DIR}/dynamic/bin/dynamic-app" | awk '{print $5}')
    echo "  dynamic-app: ${APP_SIZE_H} (${APP_SIZE} bytes)"
    DYNAMIC_TOTAL=$APP_SIZE
fi

echo "  动态库:"
LIB_COMMON_SIZE=0
LIB_MATHLIB_SIZE=0
LIB_STRINGLIB_SIZE=0

if [ -f "${BUILD_DIR}/dynamic/lib/libcommon.${LIB_EXT}" ]; then
    LIB_COMMON_SIZE=$(stat -f%z "${BUILD_DIR}/dynamic/lib/libcommon.${LIB_EXT}" 2>/dev/null || stat -c%s "${BUILD_DIR}/dynamic/lib/libcommon.${LIB_EXT}" 2>/dev/null)
    LIB_COMMON_SIZE_H=$(ls -lh "${BUILD_DIR}/dynamic/lib/libcommon.${LIB_EXT}" | awk '{print $5}')
    echo "    libcommon.${LIB_EXT}: ${LIB_COMMON_SIZE_H} (${LIB_COMMON_SIZE} bytes)"
    DYNAMIC_TOTAL=$((DYNAMIC_TOTAL + LIB_COMMON_SIZE))
fi

if [ -f "${BUILD_DIR}/dynamic/lib/libmathlib.${LIB_EXT}" ]; then
    LIB_MATHLIB_SIZE=$(stat -f%z "${BUILD_DIR}/dynamic/lib/libmathlib.${LIB_EXT}" 2>/dev/null || stat -c%s "${BUILD_DIR}/dynamic/lib/libmathlib.${LIB_EXT}" 2>/dev/null)
    LIB_MATHLIB_SIZE_H=$(ls -lh "${BUILD_DIR}/dynamic/lib/libmathlib.${LIB_EXT}" | awk '{print $5}')
    echo "    libmathlib.${LIB_EXT}: ${LIB_MATHLIB_SIZE_H} (${LIB_MATHLIB_SIZE} bytes)"
    DYNAMIC_TOTAL=$((DYNAMIC_TOTAL + LIB_MATHLIB_SIZE))
fi

if [ -f "${BUILD_DIR}/dynamic/lib/libstringlib.${LIB_EXT}" ]; then
    LIB_STRINGLIB_SIZE=$(stat -f%z "${BUILD_DIR}/dynamic/lib/libstringlib.${LIB_EXT}" 2>/dev/null || stat -c%s "${BUILD_DIR}/dynamic/lib/libstringlib.${LIB_EXT}" 2>/dev/null)
    LIB_STRINGLIB_SIZE_H=$(ls -lh "${BUILD_DIR}/dynamic/lib/libstringlib.${LIB_EXT}" | awk '{print $5}')
    echo "    libstringlib.${LIB_EXT}: ${LIB_STRINGLIB_SIZE_H} (${LIB_STRINGLIB_SIZE} bytes)"
    DYNAMIC_TOTAL=$((DYNAMIC_TOTAL + LIB_STRINGLIB_SIZE))
fi

# 计算总计
if [ "$OS_TYPE" = "Darwin" ]; then
    DYNAMIC_TOTAL_H=$(ls -lh "${BUILD_DIR}/dynamic/bin/dynamic-app" | awk -v size=$DYNAMIC_TOTAL 'BEGIN {
        split("B KB MB GB", units)
        unit = 1
        while (size >= 1024 && unit < 4) {
            size = size / 1024
            unit++
        }
        printf "%.1f%s", size, units[unit]
    }')
else
    DYNAMIC_TOTAL_H=$(numfmt --to=iec-i --suffix=B $DYNAMIC_TOTAL 2>/dev/null || echo "$DYNAMIC_TOTAL bytes")
fi
echo "  总计: ${DYNAMIC_TOTAL_H} (${DYNAMIC_TOTAL} bytes)"

# 计算差异
if [ -n "$STATIC_TOTAL" ] && [ -n "$DYNAMIC_TOTAL" ] && [ $STATIC_TOTAL -gt 0 ]; then
    echo -e "\n${YELLOW}对比分析:${NC}"
    DIFF=$((DYNAMIC_TOTAL - STATIC_TOTAL))
    
    if [ $DIFF -gt 0 ]; then
        if [ "$OS_TYPE" = "Darwin" ]; then
            DIFF_H=$(ls -lh "${BUILD_DIR}/dynamic/bin/dynamic-app" | awk -v size=$DIFF 'BEGIN {
                split("B KB MB GB", units)
                unit = 1
                while (size >= 1024 && unit < 4) {
                    size = size / 1024
                    unit++
                }
                printf "%.1f%s", size, units[unit]
            }')
        else
            DIFF_H=$(numfmt --to=iec-i --suffix=B $DIFF 2>/dev/null || echo "$DIFF bytes")
        fi
        PERCENT=$(awk "BEGIN {printf \"%.2f\", (($DIFF * 1.0) / $STATIC_TOTAL) * 100}")
        echo "  动态链接比静态链接大: ${DIFF_H} (${PERCENT}%)"
    elif [ $DIFF -lt 0 ]; then
        DIFF_ABS=$((-DIFF))
        if [ "$OS_TYPE" = "Darwin" ]; then
            DIFF_H=$(ls -lh "${BUILD_DIR}/dynamic/bin/dynamic-app" | awk -v size=$DIFF_ABS 'BEGIN {
                split("B KB MB GB", units)
                unit = 1
                while (size >= 1024 && unit < 4) {
                    size = size / 1024
                    unit++
                }
                printf "%.1f%s", size, units[unit]
            }')
        else
            DIFF_H=$(numfmt --to=iec-i --suffix=B $DIFF_ABS 2>/dev/null || echo "$DIFF_ABS bytes")
        fi
        PERCENT=$(awk "BEGIN {printf \"%.2f\", (($DIFF_ABS * 1.0) / $STATIC_TOTAL) * 100}")
        echo "  静态链接比动态链接大: ${DIFF_H} (${PERCENT}%)"
    else
        echo "  两者大小相同"
    fi
fi

echo -e "\n${GREEN}========================================${NC}"
echo -e "${GREEN}构建成功完成！${NC}"
echo -e "${GREEN}========================================${NC}"
echo ""
echo "运行静态链接应用: ${BUILD_DIR}/static/run.sh"
echo "运行动态链接应用: ${BUILD_DIR}/dynamic/run.sh"
echo ""
