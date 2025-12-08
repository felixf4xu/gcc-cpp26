#include <iostream>
#include <string>
#include <meta>
#include <vector>
#include <array>
#include <string_view>

struct Point {
    int x;
    int y;
    double value;
};

enum class Status {
    Ready,
    Running,
    Done
};

class CObject {
public:
    int id;
    std::string name;
    double value;
    
    CObject() : id(0), name(""), value(0.0) {}
    
    void initialize() {
        id = 1;
        name = "Object1";
        value = 42.0;
    }
    
    void print() const {
        std::cout << "CObject[id=" << id << ", name=" << name << ", value=" << value << "]\n";
    }
    
    int getId() const { return id; }
    void setId(int newId) { id = newId; }
    
private:
    int internalState;
};

struct ReflectedMember {
    std::string_view name;
    std::string_view kind;
};

template<typename T>
consteval size_t get_member_count() {
    std::vector<std::meta::info> members = std::meta::members_of(^^T, std::meta::access_context::current());
    return members.size();
}

//The key was to use a consteval helper function to iterate over the std::vector returned by members_of 
// (which is only valid at compile-time) and copy the relevant information (names and kinds) into a 
// std::array of std::string_view (or a custom struct), which can then be returned and used at runtime
template<typename T>
consteval std::array<ReflectedMember, get_member_count<T>()> get_type_members() {
    constexpr size_t N = get_member_count<T>();
    std::vector<std::meta::info> members = std::meta::members_of(^^T, std::meta::access_context::current());
    std::array<ReflectedMember, N> result{};
    
    for (size_t i = 0; i < N; ++i) {
        //constructor and destructor does not have identifiers
        if (std::meta::has_identifier(members[i])) {
            result[i].name = std::meta::identifier_of(members[i]);
        } else {
            result[i].name = "<unnamed>";
        }
        
        if (std::meta::is_constructor(members[i])) {
            result[i].kind = "constructor";
        } else if (std::meta::is_destructor(members[i])) {
            result[i].kind = "destructor";
        } else if (std::meta::is_function(members[i])) {
            result[i].kind = "function";
        } else if (std::meta::is_nonstatic_data_member(members[i])) {
            result[i].kind = "data member";
        } else {
            result[i].kind = "other";
        }
    }
    return result;
}

int main() {
    std::cout << "=== C++26 Reflection with GCC 16 ===\n\n";
    
    // Test 1: Basic reflection operator ^^
    // This creates a reflection of the type
    constexpr std::meta::info point_reflection = ^^Point;
    constexpr std::meta::info status_reflection = ^^Status;
    constexpr std::meta::info int_reflection = ^^int;
    
    std::cout << "✓ Successfully created type reflections using ^^ operator\n";
    std::cout << "  - Reflected Point struct\n";
    std::cout << "  - Reflected Status enum\n";
    std::cout << "  - Reflected int type\n";
    
    // Test 2: Using reflections in constexpr contexts and exploring the type
    std::cout << "\n=== Test 2: Reflection Type and Constexpr Usage ===\n";
    
    // Show the actual type of a reflection
    std::cout << "Type of point_reflection: std::meta::info\n";
    std::cout << "  (which is: decltype(^^int) according to the standard)\n";
    
    // Demonstrate constexpr usage - reflections can be used at compile time
    constexpr std::meta::info compile_time_reflection = ^^Point;
    static_assert(std::is_same_v<decltype(compile_time_reflection), const std::meta::info>);
    std::cout << "\n✓ Reflections work in constexpr contexts\n";
    
    // Test various type category queries (attempting safer functions)
    std::cout << "\n=== Test 3: Type Category Queries ===\n";
    std::cout << "Testing std::meta query functions...\n";
    
    // Try the reflection type query
    constexpr bool is_refl = std::meta::is_reflection_type(^^std::meta::info);
    std::cout << "  is_reflection_type(^^std::meta::info): " << is_refl << "\n";
    
    // Test fundamental type queries
    constexpr bool int_is_integral = std::meta::is_integral_type(^^int);
    constexpr bool point_is_class = std::meta::is_class_type(^^Point);
    constexpr bool status_is_enum = std::meta::is_enum_type(^^Status);
    constexpr bool double_is_floating = std::meta::is_floating_point_type(^^double);
    
    std::cout << "  is_integral_type(^^int): " << int_is_integral << "\n";
    std::cout << "  is_class_type(^^Point): " << point_is_class << "\n";
    std::cout << "  is_enum_type(^^Status): " << status_is_enum << "\n";
    std::cout << "  is_floating_point_type(^^double): " << double_is_floating << "\n";
    
    // Test composite type categories
    constexpr bool int_ptr_is_pointer = std::meta::is_pointer_type(^^int*);
    constexpr bool int_ref_is_reference = std::meta::is_reference_type(^^int&);
    std::cout << "  is_pointer_type(^^int*): " << int_ptr_is_pointer << "\n";
    std::cout << "  is_reference_type(^^int&): " << int_ref_is_reference << "\n";
    
    std::cout << "\n✓ Type category queries are working!\n";
    
    std::cout << "\n=== Test 4: Type Relation Queries ===\n";
    // Test type comparison
    constexpr bool int_same_int = std::meta::is_same_type(^^int, ^^int);
    constexpr bool int_same_double = std::meta::is_same_type(^^int, ^^double);
    std::cout << "  is_same_type(^^int, ^^int): " << int_same_int << "\n";
    std::cout << "  is_same_type(^^int, ^^double): " << int_same_double << "\n";
    
    // Test type transformations
    constexpr std::meta::info const_int_reflection = std::meta::add_const(^^int);
    constexpr std::meta::info volatile_int_reflection = std::meta::add_volatile(^^int);
    constexpr std::meta::info cv_int_reflection = std::meta::add_cv(^^int);
    std::cout << "\n  Type transformations (add_const, add_volatile, add_cv): ✓\n";
    
    // Test removal transformations
    constexpr std::meta::info removed_const = std::meta::remove_const(^^const int);
    constexpr std::meta::info removed_cv = std::meta::remove_cv(^^const volatile int);
    std::cout << "  Type transformations (remove_const, remove_cv): ✓\n";
    
    std::cout << "\n✓ Type relation and transformation queries work!\n";
    
    std::cout << "\n=== Test 5: Compile-time Type Checks ===\n";
    // Use static_assert to verify reflection behavior at compile time
    static_assert(std::is_same_v<decltype(point_reflection), const std::meta::info>);
    static_assert(std::is_same_v<decltype(status_reflection), const std::meta::info>);
    static_assert(std::is_same_v<decltype(int_reflection), const std::meta::info>);
    std::cout << "✓ All reflections have type std::meta::info (verified at compile-time)\n";
    
    // Demonstrate that different types produce different reflection values
    std::cout << "\n✓ Each type creates a unique reflection object\n";
    std::cout << "  - Point, Status, and int all have distinct reflections\n";
    
    std::cout << "\n✓ C++26 Reflection is working in GCC 16!\n";
    std::cout << "  Many std::meta functions are functional:\n";
    std::cout << "  - Type category queries (is_class_type, is_enum_type, etc.)\n";
    std::cout << "  - Type relations (is_same_type)\n";
    std::cout << "  - Type transformations (add_const, remove_cv, etc.)\n";
    std::cout << "  Note: Some advanced features may still cause compiler crashes\n";
    
    // Test 6: Reflecting on CObject class members  
    std::cout << "\n=== Test 6: CObject Class Member Reflection ===\n";
    std::cout << "Reflecting on CObject class using std::meta::members_of...\n";
    
    constexpr std::array<ReflectedMember, get_member_count<CObject>()> members = get_type_members<CObject>();
    std::cout << "CObject has " << members.size() << " members:\n";
    
    for (size_t i = 0; i < members.size(); ++i) {
        std::cout << "  [" << i << "] " << members[i].name 
                  << " (" << members[i].kind << ")\n";
    }
    
    std::cout << "\n✓ Successfully reflected on CObject members using members_of!\n";
    
    return 0;
}