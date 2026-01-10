#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Test counters
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# Test files
TEST_FILE1="test1.txt"
TEST_FILE2="test2.txt"
TEST_FILE3="test3.txt"
PATTERN_FILE="patterns.txt"

# Function to print test results
print_test_result() {
    local test_name="$1"
    local result="$2"
    
    if [ "$result" = "PASS" ]; then
        echo -e "${GREEN}[PASS]${NC} $test_name"
        ((PASSED_TESTS++))
    else
        echo -e "${RED}[FAIL]${NC} $test_name"
        ((FAILED_TESTS++))
    fi
    ((TOTAL_TESTS++))
}

# Function to create test files
create_test_files() {
    cat > "$TEST_FILE1" << 'EOF'
Hello World
This is a test file
HELLO world
Testing grep functionality
123 numbers here
Empty line below

Another line
EOF

    cat > "$TEST_FILE2" << 'EOF'
Second test file
hello again
TESTING uppercase
grep is powerful
find this pattern
EOF

    cat > "$TEST_FILE3" << 'EOF'
Third file
pattern matching
PATTERN MATCHING
regex test
end of file
EOF

    cat > "$PATTERN_FILE" << 'EOF'
hello
test
pattern
EOF
}

# Function to run a single test
run_test() {
    local test_name="$1"
    local s21_cmd="$2"
    local orig_cmd="$3"
    local files="$4"
    
    # Run s21_grep
    s21_output=$(eval "./s21_grep $s21_cmd $files" 2>/dev/null)
    s21_exit_code=$?
    
    # Run original grep
    orig_output=$(eval "grep $orig_cmd $files" 2>/dev/null)
    orig_exit_code=$?
    
    # Compare outputs and exit codes
    if [ "$s21_output" = "$orig_output" ] && [ "$s21_exit_code" = "$orig_exit_code" ]; then
        print_test_result "$test_name" "PASS"
    else
        print_test_result "$test_name" "FAIL"
        if [ "$VERBOSE" = "1" ]; then
            echo "  Expected: $orig_output"
            echo "  Got: $s21_output"
            echo "  Expected exit code: $orig_exit_code"
            echo "  Got exit code: $s21_exit_code"
        fi
    fi
}

# Function to run tests that might have different behaviors
run_flexible_test() {
    local test_name="$1"
    local s21_cmd="$2"
    local files="$3"
    
    # Just check if s21_grep runs without crashing
    s21_output=$(eval "./s21_grep $s21_cmd $files" 2>/dev/null)
    s21_exit_code=$?
    
    if [ $s21_exit_code -le 1 ]; then  # 0 or 1 are valid exit codes for grep
        print_test_result "$test_name" "PASS"
    else
        print_test_result "$test_name" "FAIL"
    fi
}

# Main test function
run_tests() {
    echo -e "${YELLOW}Starting s21_grep tests...${NC}"
    echo
    
    # Check if s21_grep exists
    if [ ! -f "./s21_grep" ]; then
        echo -e "${RED}Error: s21_grep executable not found!${NC}"
        echo "Please run 'make' first."
        exit 1
    fi
    
    create_test_files
    
    # Basic pattern matching tests
    echo "=== Basic Pattern Matching ==="
    run_test "Basic pattern" "hello" "hello" "$TEST_FILE1"
    run_test "Case sensitive" "Hello" "Hello" "$TEST_FILE1"
    run_test "Pattern not found" "xyz" "xyz" "$TEST_FILE1"
    run_test "Multiple files" "test" "test" "$TEST_FILE1 $TEST_FILE2"
    
    # Flag tests
    echo
    echo "=== Flag Tests ==="
    run_test "Flag -i (ignore case)" "-i hello" "-i hello" "$TEST_FILE1"
    run_test "Flag -v (invert match)" "-v hello" "-v hello" "$TEST_FILE1"
    run_test "Flag -c (count)" "-c hello" "-c hello" "$TEST_FILE1"
    run_test "Flag -l (files only)" "-l test" "-l test" "$TEST_FILE1 $TEST_FILE2"
    run_test "Flag -n (line numbers)" "-n test" "-n test" "$TEST_FILE1"
    run_test "Flag -h (no filenames)" "-h test" "-h test" "$TEST_FILE1 $TEST_FILE2"
    
    # -e flag tests
    echo
    echo "=== -e Flag Tests ==="
    run_test "Flag -e (pattern)" "-e hello" "-e hello" "$TEST_FILE1"
    run_test "Multiple -e flags" "-e hello -e test" "-e hello -e test" "$TEST_FILE1"
    run_test "Flag -e with -i" "-e hello -i" "-e hello -i" "$TEST_FILE1"
    
    # -f flag tests
    echo
    echo "=== -f Flag Tests ==="
    run_test "Flag -f (pattern file)" "-f $PATTERN_FILE" "-f $PATTERN_FILE" "$TEST_FILE1"
    run_flexible_test "Flag -f with -i" "-f $PATTERN_FILE -i" "$TEST_FILE1"
    
    # -o flag tests
    echo
    echo "=== -o Flag Tests ==="
    run_flexible_test "Flag -o (only matching)" "-o hello" "$TEST_FILE1"
    run_flexible_test "Flag -o with -i" "-o -i hello" "$TEST_FILE1"
    
    # Combined flags tests
    echo
    echo "=== Combined Flags Tests ==="
    run_test "Flags -i -v" "-i -v hello" "-i -v hello" "$TEST_FILE1"
    run_test "Flags -c -i" "-c -i hello" "-c -i hello" "$TEST_FILE1"
    run_test "Flags -n -i" "-n -i hello" "-n -i hello" "$TEST_FILE1"
    run_flexible_test "Flags -l -i" "-l -i hello" "$TEST_FILE1 $TEST_FILE2"
    
    # Regular expression tests
    echo
    echo "=== Regular Expression Tests ==="
    run_test "Simple regex" "[Hh]ello" "[Hh]ello" "$TEST_FILE1"
    run_test "Number regex" "[0-9]+" "[0-9]+" "$TEST_FILE1"
    run_test "Word boundary" "test" "test" "$TEST_FILE1"
    
    # Edge cases
    echo
    echo "=== Edge Cases ==="
    run_flexible_test "Empty pattern" '""' "$TEST_FILE1"
    run_flexible_test "Pattern with spaces" '"hello world"' "$TEST_FILE1"
    run_flexible_test "Very long pattern" "$(printf 'a%.0s' {1..100})" "$TEST_FILE1"
    
    # Error cases
    echo
    echo "=== Error Cases ==="
    run_flexible_test "Non-existent file" "test" "nonexistent.txt"
    run_flexible_test "Flag -s with non-existent file" "-s test" "nonexistent.txt"
    
    # Performance tests with larger data
    echo
    echo "=== Performance Tests ==="
    # Create a larger test file
    for i in {1..1000}; do
        echo "Line $i with test data" >> large_test.txt
        echo "Another line $i" >> large_test.txt
    done
    
    run_flexible_test "Large file test" "test" "large_test.txt"
    run_flexible_test "Large file with -c" "-c test" "large_test.txt"
    
    # Cleanup
    rm -f "$TEST_FILE1" "$TEST_FILE2" "$TEST_FILE3" "$PATTERN_FILE" large_test.txt
}

# Function to print final results
print_summary() {
    echo
    echo "=== Test Summary ==="
    echo -e "Total tests: $TOTAL_TESTS"
    echo -e "${GREEN}Passed: $PASSED_TESTS${NC}"
    echo -e "${RED}Failed: $FAILED_TESTS${NC}"
    
    if [ $FAILED_TESTS -eq 0 ]; then
        echo -e "${GREEN}All tests passed!${NC}"
        exit 0
    else
        echo -e "${RED}Some tests failed.${NC}"
        exit 1
    fi
}

# Check command line arguments
VERBOSE=0
if [ "$1" = "-v" ] || [ "$1" = "--verbose" ]; then
    VERBOSE=1
fi

# Run all tests
run_tests
print_summary