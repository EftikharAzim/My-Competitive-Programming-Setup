#!/bin/bash
# Automated Test Runner for CP Snippets
# Compiles and runs all tests in tests/cf_problems/ and tests/lc_problems/

set -e  # Exit on error

# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Counters
TOTAL=0
PASSED=0
FAILED=0

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}  CP Snippet Test Runner${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""

# Function to run a single test
run_test() {
    local file=$1
    local test_name=$(basename "$file" .cpp)
    
    TOTAL=$((TOTAL + 1))
    
    echo -n "Testing $test_name... "
    
    # Compile
    if g++ -std=c++20 -O2 -Wall -Wextra "$file" -o "/tmp/$test_name" 2>/dev/null; then
        # Run (with timeout of 2 seconds)
        if timeout 2s "/tmp/$test_name" > /dev/null 2>&1; then
            echo -e "${GREEN}✅ PASSED${NC}"
            PASSED=$((PASSED + 1))
        else
            echo -e "${RED}❌ FAILED (runtime error or timeout)${NC}"
            FAILED=$((FAILED + 1))
        fi
        # Cleanup
        rm -f "/tmp/$test_name"
    else
        echo -e "${RED}❌ FAILED (compilation error)${NC}"
        FAILED=$((FAILED + 1))
    fi
}

# Run LeetCode tests
echo -e "${YELLOW}Running LeetCode Tests...${NC}"
echo ""
for file in tests/lc_problems/*.cpp; do
    if [ -f "$file" ]; then
        run_test "$file"
    fi
done

echo ""

# Run Codeforces tests
echo -e "${YELLOW}Running Codeforces Tests...${NC}"
echo ""
for file in tests/cf_problems/*.cpp; do
    if [ -f "$file" ]; then
        run_test "$file"
    fi
done

echo ""
echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}  Test Summary${NC}"
echo -e "${BLUE}========================================${NC}"
echo -e "Total:  $TOTAL"
echo -e "${GREEN}Passed: $PASSED${NC}"
echo -e "${RED}Failed: $FAILED${NC}"
echo ""

if [ $FAILED -eq 0 ]; then
    echo -e "${GREEN}🎉 All tests passed!${NC}"
    exit 0
else
    echo -e "${RED}⚠️  Some tests failed${NC}"
    exit 1
fi
