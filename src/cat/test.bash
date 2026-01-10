#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Test counters
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0
FAILED_TEST_NAMES=()

# Test files directory
TEST_DIR="test_files"
mkdir -p $TEST_DIR

# Create test files
echo -e "Hello\nWorld\n\nTest file" > $TEST_DIR/test1.txt
echo -e "Line 1\nLine 2\n\n\nLine 5" > $TEST_DIR/test2.txt
echo -e "Tab\there\nNew\tline" > $TEST_DIR/test3.txt
printf "Control\x01char\x1Ftest\x7F" > $TEST_DIR/test4.txt
echo -e "" > $TEST_DIR/empty.txt
echo -e "Single line" > $TEST_DIR/single.txt

echo -e "${BLUE}=================================================${NC}"
echo -e "${BLUE}          S21_CAT TESTING FRAMEWORK${NC}"
echo -e "${BLUE}=================================================${NC}"

# Function to run a single test
run_test() {
    local test_name="$1"
    local s21_args="$2"
    local cat_args="$3"
    local test_file="$4"
    
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
    
    echo -n "Test $TOTAL_TESTS: $test_name ... "
    
    # Run both commands and capture output
    if [ -n "$test_file" ]; then
        ./s21_cat $s21_args $test_file > s21_output.txt 2>/dev/null
        cat $cat_args $test_file > cat_output.txt 2>/dev/null
    else
        ./s21_cat $s21_args > s21_output.txt 2>/dev/null
        cat $cat_args > cat_output.txt 2>/dev/null
    fi
    
    # Compare outputs
    if diff -q s21_output.txt cat_output.txt > /dev/null; then
        echo -e "${GREEN}PASSED${NC}"
        PASSED_TESTS=$((PASSED_TESTS + 1))
    else
        echo -e "${RED}FAILED${NC}"
        FAILED_TESTS=$((FAILED_TESTS + 1))
        FAILED_TEST_NAMES+=("$test_name")
    fi
    
    # Clean up
    rm -f s21_output.txt cat_output.txt
}

# Test basic functionality
run_test "Basic file output" "" "" "$TEST_DIR/test1.txt"
run_test "Empty file" "" "" "$TEST_DIR/empty.txt"
run_test "Single line file" "" "" "$TEST_DIR/single.txt"

# Test -n option (number lines)
run_test "Number all lines (-n)" "-n" "-n" "$TEST_DIR/test1.txt"
run_test "Number all lines with empty (-n)" "-n" "-n" "$TEST_DIR/test2.txt"

# Test -b option (number non-blank lines)
run_test "Number non-blank lines (-b)" "-b" "-b" "$TEST_DIR/test1.txt"
run_test "Number non-blank with empties (-b)" "-b" "-b" "$TEST_DIR/test2.txt"

# Test -s option (squeeze blank lines)
run_test "Squeeze blank lines (-s)" "-s" "-s" "$TEST_DIR/test2.txt"

# Test -E option (show line ends)
run_test "Show line ends (-E)" "-E" "-E" "$TEST_DIR/test1.txt"

# Test -T option (show tabs)
run_test "Show tabs (-T)" "-T" "-T" "$TEST_DIR/test3.txt"

# Test -v option (show non-printing)
run_test "Show non-printing (-v)" "-v" "-v" "$TEST_DIR/test4.txt"

# Test -e option (equivalent to -vE)
run_test "Show ends and non-printing (-e)" "-e" "-e" "$TEST_DIR/test1.txt"

# Test -t option (equivalent to -vT)
run_test "Show tabs and non-printing (-t)" "-t" "-t" "$TEST_DIR/test3.txt"

# Test combined options
run_test "Number and squeeze (-ns)" "-ns" "-ns" "$TEST_DIR/test2.txt"
run_test "Number non-blank and show ends (-bE)" "-bE" "-bE" "$TEST_DIR/test1.txt"
run_test "All visual options (-evT)" "-evT" "-evT" "$TEST_DIR/test3.txt"

# Test multiple files
run_test "Multiple files" "" "" "$TEST_DIR/test1.txt $TEST_DIR/test2.txt"
run_test "Multiple files with -n" "-n" "-n" "$TEST_DIR/test1.txt $TEST_DIR/test2.txt"

# Test non-existent file (should not crash)
echo -n "Test $((TOTAL_TESTS + 1)): Non-existent file handling ... "
TOTAL_TESTS=$((TOTAL_TESTS + 1))
./s21_cat nonexistent.txt 2>/dev/null
if [ $? -ne 0 ]; then
    echo -e "${GREEN}PASSED${NC}"
    PASSED_TESTS=$((PASSED_TESTS + 1))
else
    echo -e "${RED}FAILED${NC}"
    FAILED_TESTS=$((FAILED_TESTS + 1))
    FAILED_TEST_NAMES+=("Non-existent file handling")
fi

# Display results
echo -e "\n${BLUE}=================================================${NC}"
echo -e "${BLUE}                TEST RESULTS${NC}"
echo -e "${BLUE}=================================================${NC}"
echo -e "Total tests: $TOTAL_TESTS"
echo -e "${GREEN}Passed: $PASSED_TESTS${NC}"
echo -e "${RED}Failed: $FAILED_TESTS${NC}"

if [ $FAILED_TESTS -gt 0 ]; then
    echo -e "\n${RED}Failed tests:${NC}"
    for test in "${FAILED_TEST_NAMES[@]}"; do
        echo -e "${RED}  - $test${NC}"
    done
    echo -e "\n${YELLOW}Run individual tests with verbose output to debug${NC}"
fi

# Calculate success rate
if [ $TOTAL_TESTS -gt 0 ]; then
    SUCCESS_RATE=$((PASSED_TESTS * 100 / TOTAL_TESTS))
    echo -e "\nSuccess rate: ${SUCCESS_RATE}%"
    
    if [ $SUCCESS_RATE -eq 100 ]; then
        echo -e "${GREEN}🎉 All tests passed!${NC}"
    elif [ $SUCCESS_RATE -ge 90 ]; then
        echo -e "${YELLOW}⚠️  Most tests passed, minor issues${NC}"
    else
        echo -e "${RED}❌ Several tests failed, needs attention${NC}"
    fi
fi

# Clean up test files
rm -rf $TEST_DIR

exit $FAILED_TESTS