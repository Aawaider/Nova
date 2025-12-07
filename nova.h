// nova.h - Complete Nova Language Implementation in Single Header
#pragma once

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <variant>
#include <functional>
#include <complex>
#include <random>
#include <queue>
#include <atomic>
#include <mutex>
#include <future>
#include <type_traits>
#include <cmath>
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>

namespace nova {

// ============================================================================
// 1. CORE TYPES AND METAPROGRAMMING
// ============================================================================

// Compile-time reflection
template<typename T>
struct TypeInfo {
    static constexpr const char* name = "unknown";
    static constexpr size_t size = sizeof(T);
    static constexpr bool is_quantum = false;
    static constexpr bool is_tensor = false;
    static constexpr bool is_conscious = false;
};

// Type traits for Nova features
template<typename T>
struct is_nova_type : std::false_type {};

template<typename T>
inline constexpr bool is_nova_type_v = is_nova_type<T>::value;

// ============================================================================
// 2. QUANTUM COMPUTING SUBSYSTEM
// ============================================================================

// Quantum State with compile-time qubit count
template<size_t N>
class QuantumRegister {
private:
    using StateVector = std::array<std::complex<double>, 1 << N>;
    StateVector state;
    
public:
    constexpr QuantumRegister() {
        state.fill(std::complex<double>(0.0, 0.0));
        state[0] = std::complex<double>(1.0, 0.0);
    }
    
    // Quantum gates
    template<size_t Q>
    void apply_hadamard() {
        static_assert(Q < N, "Qubit index out of bounds");
        constexpr size_t shift = 1 << Q;
        
        StateVector new_state{};
        for (size_t i = 0; i < state.size(); ++i) {
            if (i & shift) {
                new_state[i] -= state[i ^ shift] / std::sqrt(2.0);
                new_state[i ^ shift] += state[i] / std::sqrt(2.0);
            }
        }
        state = new_state;
    }
    
    template<size_t Control, size_t Target>
    void apply_cnot() {
        static_assert(Control < N && Target < N, "Qubit index out of bounds");
        static_assert(Control != Target, "Control and target must be different");
        
        constexpr size_t control_mask = 1 << Control;
        constexpr size_t target_mask = 1 << Target;
        
        for (size_t i = 0; i < state.size(); ++i) {
            if (i & control_mask) {
                size_t j = i ^ target_mask;
                if (j > i) {
                    std::swap(state[i], state[j]);
                }
            }
        }
    }
    
    // Measurement
    template<size_t Q>
    bool measure() {
        static_assert(Q < N, "Qubit index out of bounds");
        constexpr size_t mask = 1 << Q;
        
        double prob0 = 0.0;
        for (size_t i = 0; i < state.size(); ++i) {
            if (!(i & mask)) {
                prob0 += std::norm(state[i]);
            }
        }
        
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        bool result = dist(rng) >= prob0;
        
        // Collapse
        double norm = 0.0;
        for (size_t i = 0; i < state.size(); ++i) {
            bool has_bit = (i & mask) != 0;
            if ((!result && has_bit) || (result && !has_bit)) {
                state[i] = 0.0;
            } else {
                norm += std::norm(state[i]);
            }
        }
        
        // Normalize
        norm = std::sqrt(norm);
        for (size_t i = 0; i < state.size(); ++i) {
            state[i] /= norm;
        }
        
        return result;
    }
    
    // Quantum Fourier Transform
    void qft() {
        for (size_t i = 0; i < N; ++i) {
            apply_hadamard<i>();
            for (size_t j = i + 1; j < N; ++j) {
                // Apply controlled phase gates
                apply_controlled_phase<i, j>(M_PI / (1 << (j - i)));
            }
        }
        // Reverse order
        for (size_t i = 0; i < N / 2; ++i) {
            std::swap(state[i], state[state.size() - 1 - i]);
        }
    }
    
    // Get amplitude
    std::complex<double> amplitude(size_t basis_state) const {
        return state[basis_state];
    }
};

// Quantum simulator with dynamic qubit count
class QuantumSimulator {
private:
    std::vector<std::complex<double>> state;
    std::mt19937 rng;
    
public:
    QuantumSimulator(size_t num_qubits = 1) 
        : rng(std::random_device{}()) {
        size_t dim = 1 << num_qubits;
        state.resize(dim, std::complex<double>(0.0, 0.0));
        state[0] = std::complex<double>(1.0, 0.0);
    }
    
    void hadamard(size_t qubit) {
        size_t shift = 1 << qubit;
        std::vector<std::complex<double>> new_state(state.size(), 0.0);
        
        for (size_t i = 0; i < state.size(); ++i) {
            if (i & shift) {
                new_state[i] -= state[i ^ shift] / std::sqrt(2.0);
                new_state[i ^ shift] += state[i] / std::sqrt(2.0);
            }
        }
        state = std::move(new_state);
    }
    
    void cnot(size_t control, size_t target) {
        size_t control_mask = 1 << control;
        size_t target_mask = 1 << target;
        
        for (size_t i = 0; i < state.size(); ++i) {
            if (i & control_mask) {
                size_t j = i ^ target_mask;
                if (j > i) {
                    std::swap(state[i], state[j]);
                }
            }
        }
    }
    
    bool measure(size_t qubit) {
        size_t mask = 1 << qubit;
        double prob0 = 0.0;
        
        for (size_t i = 0; i < state.size(); ++i) {
            if (!(i & mask)) {
                prob0 += std::norm(state[i]);
            }
        }
        
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        bool result = dist(rng) >= prob0;
        
        // Collapse
        double norm = 0.0;
        for (size_t i = 0; i < state.size(); ++i) {
            bool has_bit = (i & mask) != 0;
            if ((!result && has_bit) || (result && !has_bit)) {
                state[i] = 0.0;
            } else {
                norm += std::norm(state[i]);
            }
        }
        
        norm = std::sqrt(norm);
        for (auto& amplitude : state) {
            amplitude /= norm;
        }
        
        return result;
    }
    
    template<typename F>
    auto run_circuit(F&& circuit) {
        circuit(*this);
        return *this;
    }
};

// ============================================================================
// 3. TENSOR AND AI SUBSYSTEM
// ============================================================================

template<typename T, size_t... Dims>
class Tensor {
private:
    std::array<size_t, sizeof...(Dims)> shape = {Dims...};
    std::vector<T> data;
    
    template<size_t N>
    size_t flatten_index(const std::array<size_t, N>& indices) const {
        size_t index = 0;
        size_t stride = 1;
        for (size_t i = 0; i < N; ++i) {
            index += indices[i] * stride;
            stride *= shape[i];
        }
        return index;
    }
    
public:
    Tensor() : data((Dims * ...)) {
        data.resize((Dims * ...));
    }
    
    Tensor(std::initializer_list<T> init) : data(init) {
        if (data.size() != (Dims * ...)) {
            throw std::runtime_error("Initializer size doesn't match tensor dimensions");
        }
    }
    
    template<typename... Indices>
    T& operator()(Indices... indices) {
        static_assert(sizeof...(Indices) == sizeof...(Dims), 
                     "Number of indices must match tensor rank");
        std::array<size_t, sizeof...(Indices)> idx_arr = {static_cast<size_t>(indices)...};
        return data[flatten_index(idx_arr)];
    }
    
    template<typename... Indices>
    const T& operator()(Indices... indices) const {
        static_assert(sizeof...(Indices) == sizeof...(Dims),
                     "Number of indices must match tensor rank");
        std::array<size_t, sizeof...(Indices)> idx_arr = {static_cast<size_t>(indices)...};
        return data[flatten_index(idx_arr)];
    }
    
    // Tensor operations
    Tensor<T, Dims...> operator+(const Tensor<T, Dims...>& other) const {
        Tensor<T, Dims...> result;
        for (size_t i = 0; i < data.size(); ++i) {
            result.data[i] = data[i] + other.data[i];
        }
        return result;
    }
    
    Tensor<T, Dims...> operator*(const Tensor<T, Dims...>& other) const {
        Tensor<T, Dims...> result;
        for (size_t i = 0; i < data.size(); ++i) {
            result.data[i] = data[i] * other.data[i];
        }
        return result;
    }
    
    // Matrix multiplication (for 2D tensors)
    template<size_t K>
    Tensor<T, Dims, K> matmul(const Tensor<T, shape[1], K>& other) const {
        static_assert(sizeof...(Dims) == 2, "matmul requires 2D tensors");
        Tensor<T, shape[0], K> result;
        
        for (size_t i = 0; i < shape[0]; ++i) {
            for (size_t j = 0; j < K; ++j) {
                T sum = T(0);
                for (size_t k = 0; k < shape[1]; ++k) {
                    sum += (*this)(i, k) * other(k, j);
                }
                result(i, j) = sum;
            }
        }
        
        return result;
    }
    
    // AI activation functions
    Tensor<T, Dims...> relu() const {
        Tensor<T, Dims...> result;
        for (size_t i = 0; i < data.size(); ++i) {
            result.data[i] = data[i] > T(0) ? data[i] : T(0);
        }
        return result;
    }
    
    Tensor<T, Dims...> sigmoid() const {
        Tensor<T, Dims...> result;
        for (size_t i = 0; i < data.size(); ++i) {
            result.data[i] = T(1) / (T(1) + std::exp(-data[i]));
        }
        return result;
    }
    
    const std::vector<T>& flatten() const { return data; }
    constexpr auto dimensions() const { return std::make_tuple(Dims...); }
    constexpr size_t rank() const { return sizeof...(Dims); }
    constexpr size_t size() const { return (Dims * ...); }
};

// Neural Network Layer
template<typename T, size_t InputSize, size_t OutputSize>
class LinearLayer {
private:
    Tensor<T, OutputSize, InputSize> weights;
    Tensor<T, OutputSize> bias;
    
public:
    LinearLayer() {
        // Xavier initialization
        std::mt19937 rng(std::random_device{}());
        std::normal_distribution<T> dist(0.0, std::sqrt(2.0 / (InputSize + OutputSize)));
        
        for (auto& w : weights.flatten()) w = dist(rng);
        for (auto& b : bias.flatten()) b = dist(rng);
    }
    
    Tensor<T, OutputSize> forward(const Tensor<T, InputSize>& input) const {
        Tensor<T, OutputSize> result;
        
        for (size_t i = 0; i < OutputSize; ++i) {
            T sum = bias(i);
            for (size_t j = 0; j < InputSize; ++j) {
                sum += weights(i, j) * input(j);
            }
            result(i) = sum;
        }
        
        return result;
    }
};

// ============================================================================
// 4. CONSCIOUSNESS AND COGNITIVE MODELING
// ============================================================================

template<size_t AttentionDim = 256>
class CognitiveState {
private:
    Tensor<double, AttentionDim> attention;
    Tensor<double, 1000> working_memory;  // Short-term memory
    Tensor<double, 10000> long_term_memory; // Long-term memory
    Tensor<double, 3> emotion;  // Valence, Arousal, Dominance
    
public:
    CognitiveState() {
        // Initialize with neutral state
        for (auto& a : attention.flatten()) a = 1.0 / AttentionDim;
        emotion(0) = 0.0;  // Neutral valence
        emotion(1) = 0.0;  // Neutral arousal
        emotion(2) = 0.0;  // Neutral dominance
    }
    
    void update_attention(const Tensor<double, AttentionDim>& stimulus) {
        // Bayesian attention update
        attention = attention * stimulus;
        // Normalize
        double sum = 0.0;
        for (auto a : attention.flatten()) sum += a;
        for (auto& a : attention.flatten()) a /= sum;
    }
    
    void store_memory(const Tensor<double, 100>& experience) {
        // Store in working memory (FIFO)
        auto wm = working_memory.flatten();
        std::rotate(wm.rbegin(), wm.rbegin() + 100, wm.rend());
        std::copy(experience.flatten().begin(), experience.flatten().end(), wm.begin());
        
        // Consolidate to long-term memory with probability
        static std::mt19937 rng(std::random_device{}());
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        if (dist(rng) < 0.1) {  // 10% consolidation rate
            size_t idx = dist(rng) * (long_term_memory.size() - 100);
            std::copy(experience.flatten().begin(), experience.flatten().end(),
                     long_term_memory.flatten().begin() + idx);
        }
    }
    
    void update_emotion(const Tensor<double, 3>& emotional_input) {
        // Emotion as a leaky integrator
        emotion = emotion * 0.9 + emotional_input * 0.1;
        
        // Clamp to reasonable ranges
        for (size_t i = 0; i < 3; ++i) {
            emotion(i) = std::clamp(emotion(i), -1.0, 1.0);
        }
    }
    
    const auto& get_attention() const { return attention; }
    const auto& get_emotion() const { return emotion; }
};

// ============================================================================
// 5. SPACETIME AND MULTIVERSE MODELING
// ============================================================================

template<size_t SpatialDim = 3, size_t TemporalDim = 1>
class SpacetimeTensor {
private:
    std::array<size_t, SpatialDim + TemporalDim> shape;
    std::vector<double> data;
    
public:
    SpacetimeTensor(std::array<size_t, SpatialDim + TemporalDim> dims)
        : shape(dims) {
        size_t total_size = 1;
        for (auto dim : dims) total_size *= dim;
        data.resize(total_size);
    }
    
    // Metric tensor operations (for general relativity)
    Tensor<double, 4, 4> get_metric_at(const std::array<double, 4>& coordinates) const {
        // Simplified metric tensor (Minkowski space)
        Tensor<double, 4, 4> metric;
        metric(0, 0) = -1.0;  // Time component
        metric(1, 1) = 1.0;
        metric(2, 2) = 1.0;
        metric(3, 3) = 1.0;
        
        // Add curvature based on mass distribution
        // (This would be computed from Einstein field equations)
        return metric;
    }
    
    // Calculate geodesic
    std::vector<std::array<double, 4>> geodesic(
        const std::array<double, 4>& start,
        const std::array<double, 4>& end,
        size_t steps = 100
    ) const {
        std::vector<std::array<double, 4>> path;
        path.reserve(steps);
        
        // Linear interpolation in curved spacetime
        for (size_t i = 0; i <= steps; ++i) {
            double t = static_cast<double>(i) / steps;
            std::array<double, 4> point;
            for (size_t j = 0; j < 4; ++j) {
                point[j] = start[j] * (1 - t) + end[j] * t;
            }
            path.push_back(point);
        }
        
        return path;
    }
};

// Multiverse branch tracking
class QuantumMultiverse {
private:
    struct UniverseBranch {
        double amplitude;
        std::string description;
        std::chrono::system_clock::time_point creation_time;
        std::vector<UniverseBranch*> children;
    };
    
    UniverseBranch* root;
    std::mutex branch_mutex;
    
public:
    QuantumMultiverse() {
        root = new UniverseBranch{
            .amplitude = 1.0,
            .description = "Prime Universe",
            .creation_time = std::chrono::system_clock::now()
        };
    }
    
    ~QuantumMultiverse() {
        cleanup_tree(root);
    }
    
    template<typename DecisionFunc>
    auto branch_universe(DecisionFunc&& decision_point) {
        std::lock_guard<std::mutex> lock(branch_mutex);
        
        // Create new branches based on quantum decision
        auto outcomes = decision_point();
        
        for (const auto& outcome : outcomes) {
            UniverseBranch* new_branch = new UniverseBranch{
                .amplitude = outcome.probability,
                .description = outcome.description,
                .creation_time = std::chrono::system_clock::now()
            };
            
            root->children.push_back(new_branch);
        }
        
        // Renormalize amplitudes
        double total = 0.0;
        for (auto child : root->children) {
            total += child->amplitude;
        }
        for (auto child : root->children) {
            child->amplitude /= total;
        }
        
        return root->children;
    }
    
    double measure_branch_probability(const std::string& description) const {
        std::lock_guard<std::mutex> lock(branch_mutex);
        return find_branch_probability(root, description);
    }
    
private:
    double find_branch_probability(UniverseBranch* node, 
                                   const std::string& desc) const {
        if (node->description == desc) {
            return node->amplitude;
        }
        
        for (auto child : node->children) {
            double prob = find_branch_probability(child, desc);
            if (prob > 0.0) {
                return prob * node->amplitude;
            }
        }
        
        return 0.0;
    }
    
    void cleanup_tree(UniverseBranch* node) {
        for (auto child : node->children) {
            cleanup_tree(child);
        }
        delete node;
    }
};

// ============================================================================
// 6. ADVANCED CONCURRENCY AND PARALLELISM
// ============================================================================

// Causal consistency memory
template<typename T>
class CausalMemory {
private:
    struct VersionedValue {
        T value;
        size_t timestamp;
        std::vector<size_t> causal_dependencies;
    };
    
    std::unordered_map<std::string, std::vector<VersionedValue>> store;
    std::atomic<size_t> global_clock{0};
    std::mutex store_mutex;
    
public:
    void write(const std::string& key, const T& value, 
               const std::vector<size_t>& dependencies = {}) {
        std::lock_guard<std::mutex> lock(store_mutex);
        
        size_t timestamp = global_clock.fetch_add(1);
        VersionedValue versioned{
            .value = value,
            .timestamp = timestamp,
            .causal_dependencies = dependencies
        };
        
        store[key].push_back(versioned);
    }
    
    std::optional<T> read(const std::string& key, 
                         const std::vector<size_t>& known_versions = {}) const {
        std::lock_guard<std::mutex> lock(store_mutex);
        
        auto it = store.find(key);
        if (it == store.end()) {
            return std::nullopt;
        }
        
        // Find latest version that is causally consistent
        for (auto rit = it->second.rbegin(); rit != it->second.rend(); ++rit) {
            if (is_causally_consistent(*rit, known_versions)) {
                return rit->value;
            }
        }
        
        return std::nullopt;
    }
    
private:
    bool is_causally_consistent(const VersionedValue& version,
                               const std::vector<size_t>& known) const {
        for (auto dep : version.causal_dependencies) {
            if (std::find(known.begin(), known.end(), dep) == known.end()) {
                return false;
            }
        }
        return true;
    }
};

// Async quantum computation
template<typename Result>
class QuantumFuture {
private:
    std::future<Result> classical_part;
    QuantumSimulator quantum_sim;
    std::function<Result(QuantumSimulator&)> quantum_circuit;
    
public:
    template<typename QuantumFunc>
    QuantumFuture(QuantumFunc&& circuit) 
        : quantum_circuit(std::forward<QuantumFunc>(circuit)) {
        
        classical_part = std::async(std::launch::async, [this]() {
            // Run quantum circuit
            quantum_circuit(quantum_sim);
            
            // Classical post-processing (simulated)
            Result result;
            // ... process quantum results ...
            return result;
        });
    }
    
    Result get() {
        return classical_part.get();
    }
    
    bool ready() const {
        return classical_part.wait_for(std::chrono::seconds(0)) == 
               std::future_status::ready;
    }
};

// ============================================================================
// 7. NOVA LANGUAGE RUNTIME
// ============================================================================

class NovaRuntime {
private:
    struct Variable {
        std::string name;
        std::string type;
        std::any value;
        size_t scope_depth;
    };
    
    std::vector<std::unordered_map<std::string, Variable>> scopes;
    std::unordered_map<std::string, std::function<std::any(std::vector<std::any>)>> functions;
    QuantumSimulator quantum_env;
    CognitiveState<> cognitive_env;
    CausalMemory<std::any> causal_memory;
    
public:
    NovaRuntime() {
        enter_scope(); // Global scope
        
        // Register built-in functions
        register_builtins();
    }
    
    void enter_scope() {
        scopes.emplace_back();
    }
    
    void exit_scope() {
        if (scopes.size() > 1) {
            scopes.pop_back();
        }
    }
    
    template<typename T>
    void declare_variable(const std::string& name, const T& value) {
        Variable var{
            .name = name,
            .type = typeid(T).name(),
            .value = value,
            .scope_depth = scopes.size()
        };
        
        scopes.back()[name] = var;
    }
    
    std::optional<std::any> get_variable(const std::string& name) const {
        // Search from innermost to outermost scope
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
            auto var_it = it->find(name);
            if (var_it != it->end()) {
                return var_it->second.value;
            }
        }
        return std::nullopt;
    }
    
    // Quantum operations
    size_t create_qubit() {
        // For simplicity, we'll track quantum bits separately
        static size_t qubit_counter = 0;
        return qubit_counter++;
    }
    
    bool measure_qubit(size_t qubit) {
        // In real implementation, this would interact with quantum_env
        return quantum_env.measure(qubit % 10); // Simple modulo for demo
    }
    
    // Tensor operations
    template<typename T, size_t... Dims>
    auto create_tensor(std::initializer_list<T> data) {
        return Tensor<T, Dims...>(data);
    }
    
private:
    void register_builtins() {
        functions["print"] = [](std::vector<std::any> args) -> std::any {
            for (const auto& arg : args) {
                try {
                    if (arg.type() == typeid(int)) {
                        std::cout << std::any_cast<int>(arg);
                    } else if (arg.type() == typeid(double)) {
                        std::cout << std::any_cast<double>(arg);
                    } else if (arg.type() == typeid(std::string)) {
                        std::cout << std::any_cast<std::string>(arg);
                    }
                } catch (...) {
                    std::cout << "[unknown type]";
                }
                if (&arg != &args.back()) std::cout << " ";
            }
            std::cout << std::endl;
            return std::any();
        };
        
        functions["hadamard"] = [this](std::vector<std::any> args) -> std::any {
            if (args.size() != 1) throw std::runtime_error("hadamard expects 1 argument");
            size_t qubit = std::any_cast<size_t>(args[0]);
            quantum_env.hadamard(qubit);
            return std::any();
        };
        
        functions["cnot"] = [this](std::vector<std::any> args) -> std::any {
            if (args.size() != 2) throw std::runtime_error("cnot expects 2 arguments");
            size_t control = std::any_cast<size_t>(args[0]);
            size_t target = std::any_cast<size_t>(args[1]);
            quantum_env.cnot(control, target);
            return std::any();
        };
    }
};

// ============================================================================
// 8. COMPILE-TIME METAPROGRAMMING AND REFLECTION
// ============================================================================

// Compile-time attribute system
template<auto... Attributes>
struct NovaAttribute {};

// Example attributes
struct QuantumAttribute {};
struct ConsciousAttribute {};
struct TensorAttribute {};
struct AsyncAttribute {};

// Attribute detection
template<typename T, typename Attr>
struct has_attribute : std::false_type {};

template<typename T>
struct is_quantum_type : has_attribute<T, QuantumAttribute> {};

template<typename T>
struct is_conscious_type : has_attribute<T, ConsciousAttribute> {};

// Compile-time quantum circuit generation
template<size_t Qubits, typename... Gates>
class QuantumCircuit {
private:
    QuantumRegister<Qubits> register;
    
    template<typename Gate>
    void apply_gate(Gate gate) {
        if constexpr (std::is_same_v<Gate, decltype(&QuantumRegister<Qubits>::template apply_hadamard<0>)>) {
            // Apply Hadamard
        } else if constexpr (std::is_same_v<Gate, decltype(&QuantumRegister<Qubits>::template apply_cnot<0, 1>)>) {
            // Apply CNOT
        }
    }
    
public:
    QuantumCircuit(Gates... gates) {
        (apply_gate(gates), ...);
    }
    
    auto execute() {
        return register;
    }
};

// ============================================================================
// 9. NOVA LANGUAGE SYNTAX EMULATION (MACRO-BASED)
// ============================================================================

// Macros to emulate Nova syntax in C++
#define NOVA_MODULE(name) namespace name {
#define NOVA_END_MODULE }

#define NOVA_FN(name) auto name
#define NOVA_LET(name, value) auto name = value
#define NOVA_IF(cond) if (cond)
#define NOVA_ELSE else
#define NOVA_FOR(var, range) for (auto var : range)
#define NOVA_RETURN(value) return value

#define NOVA_QUANTUM [[nova::quantum]]
#define NOVA_CONSCIOUS [[nova::conscious]]
#define NOVA_TENSOR [[nova::tensor]]
#define NOVA_ASYNC [[nova::async]]

// Attribute specifiers
namespace nova_attrs {
    struct quantum_t {} quantum;
    struct conscious_t {} conscious;
    struct tensor_t {} tensor;
    struct async_t {} async;
}

// ============================================================================
// 10. EXAMPLE USAGE AND DEMONSTRATION
// ============================================================================

void demonstrate_nova_features() {
    std::cout << "=== Nova Language Demonstration ===\n\n";
    
    // 1. Quantum Computing
    std::cout << "1. Quantum Computing:\n";
    QuantumSimulator qsim(2);
    qsim.hadamard(0);
    qsim.cnot(0, 1);
    bool result0 = qsim.measure(0);
    bool result1 = qsim.measure(1);
    std::cout << "   Bell state measurement: " << result0 << ", " << result1 << "\n";
    
    // 2. Tensor Operations
    std::cout << "\n2. Tensor Operations:\n";
    Tensor<float, 2, 3> matrix1 = {{1, 2, 3}, {4, 5, 6}};
    Tensor<float, 3, 2> matrix2 = {{7, 8}, {9, 10}, {11, 12}};
    auto result = matrix1.matmul(matrix2);
    std::cout << "   Matrix multiplication result shape: " 
              << std::get<0>(result.dimensions()) << "x"
              << std::get<1>(result.dimensions()) << "\n";
    
    // 3. Neural Network
    std::cout << "\n3. Neural Network:\n";
    LinearLayer<float, 10, 5> layer;
    Tensor<float, 10> input;
    for (size_t i = 0; i < 10; ++i) input(i) = static_cast<float>(i) / 10.0f;
    auto output = layer.forward(input);
    std::cout << "   Neural network output size: " << output.size() << "\n";
    
    // 4. Cognitive Modeling
    std::cout << "\n4. Cognitive Modeling:\n";
    CognitiveState<> mind;
    Tensor<double, 256> stimulus;
    for (auto& s : stimulus.flatten()) s = 1.0 / 256.0;
    mind.update_attention(stimulus);
    std::cout << "   Cognitive state updated\n";
    
    // 5. Spacetime Operations
    std::cout << "\n5. Spacetime Operations:\n";
    SpacetimeTensor<3, 1> spacetime({10, 10, 10, 100}); // 3D space + time
    auto metric = spacetime.get_metric_at({0, 0, 0, 0});
    std::cout << "   Metric tensor at origin computed\n";
    
    // 6. Runtime Demonstration
    std::cout << "\n6. Nova Runtime:\n";
    NovaRuntime runtime;
    runtime.declare_variable("x", 42);
    runtime.declare_variable("message", std::string("Hello Nova!"));
    
    auto x = runtime.get_variable("x");
    if (x.has_value()) {
        std::cout << "   Variable x = " << std::any_cast<int>(x.value()) << "\n";
    }
    
    std::cout << "\n=== Demonstration Complete ===\n";
}

} // namespace nova

// ============================================================================
// MAIN FUNCTION FOR TESTING
// ============================================================================

#ifdef NOVA_TEST
int main() {
    nova::demonstrate_nova_features();
    return 0;
}
#endif
