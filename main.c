/*
 * AIMA - modular AI architecture prototype.
 *
 * This is a deterministic module-integration demonstration. It does not
 * train a model, perform real image recognition, provide natural-language
 * understanding, or demonstrate artificial general intelligence.
 *
 * The four modules exchange data through an explicit pipeline:
 *
 *     environment -> vision -> reasoning -> language
 *                        learning <- (observes every stage)
 *
 * A bounded self-improvement loop refines the learning state until it runs
 * out of retry budget or stops making progress. All sample data and feedback
 * are computed, never random, so output is byte-for-byte reproducible.
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_ITERATIONS 1000u
#define MAX_RETRIES 5u
#define SUCCESS_THRESHOLD 0.8

typedef struct {
    double learning_rate;
    double last_reward;
    unsigned observations;
    unsigned successful_updates;
} LearningModule;

typedef struct {
    unsigned knowledge_base_size;
    unsigned inferences;
} ReasoningModule;

typedef struct {
    unsigned image_width;
    unsigned image_height;
    unsigned detected_objects;
} VisionModule;

typedef struct {
    unsigned vocabulary_size;
    unsigned tokens_generated;
    char last_output[512];
} LanguageModule;

typedef struct {
    unsigned vision_signal;
    char language_input[256];
} EnvironmentData;

typedef struct {
    LearningModule learning;
    ReasoningModule reasoning;
    VisionModule vision;
    LanguageModule language;
    EnvironmentData environment;
} SystemState;

/*
 * Deterministic sample input for iteration 1, 2, 3, ...
 * The signal grows by a fixed step so the run never depends on the clock or
 * a random seed.
 */
static unsigned sample_vision_signal(unsigned iteration) {
    return 9u + 9u * iteration;
}

static void gather_data(EnvironmentData *environment, unsigned iteration) {
    if (!environment) return;

    environment->vision_signal = sample_vision_signal(iteration);
    (void)snprintf(environment->language_input, sizeof(environment->language_input),
                   "AIMA observation %u with %u objects",
                   environment->vision_signal, environment->vision_signal / 10u);
}

static void update_vision(VisionModule *vision, const EnvironmentData *environment) {
    if (!vision || !environment) return;

    vision->image_width = environment->vision_signal;
    vision->image_height = environment->vision_signal;
    vision->detected_objects = environment->vision_signal / 10u;
}

/* Convert one vision observation into an inspectable knowledge update. */
static void update_reasoning(ReasoningModule *reasoning, const VisionModule *vision) {
    if (!reasoning || !vision) return;

    if (vision->detected_objects > 0u) {
        reasoning->knowledge_base_size += vision->detected_objects;
        ++reasoning->inferences;
    }
}

static unsigned count_tokens(const char *text) {
    unsigned tokens = 0u;
    bool in_token = false;

    for (const char *cursor = text; cursor != NULL && *cursor != '\0'; ++cursor) {
        bool is_space = (*cursor == ' ' || *cursor == '\t' || *cursor == '\n');
        if (!is_space && !in_token) {
            ++tokens;
            in_token = true;
        } else if (is_space) {
            in_token = false;
        }
    }

    return tokens;
}

/* Turn the reasoning result into a generated language report. */
static void update_language(LanguageModule *language, const ReasoningModule *reasoning,
                            const EnvironmentData *environment) {
    if (!language || !reasoning || !environment) return;

    (void)snprintf(language->last_output, sizeof(language->last_output),
                   "report: %s; knowledge %u objects %u inferences %u",
                   environment->language_input, reasoning->knowledge_base_size,
                   environment->vision_signal / 10u, reasoning->inferences);

    unsigned length = (unsigned)strlen(language->last_output);
    if (length > language->vocabulary_size) language->vocabulary_size = length;
    language->tokens_generated += count_tokens(language->last_output);
}

/*
 * Score the knowledge gained in this cycle. Reward is the fraction of the
 * new knowledge relative to that knowledge plus the current learning rate,
 * so it is always in [0, 1) and improves as the module learns more.
 */
static bool update_learning(LearningModule *learning, unsigned previous_knowledge,
                            unsigned current_knowledge) {
    if (!learning) return false;

    ++learning->observations;

    unsigned gained = (current_knowledge > previous_knowledge)
                          ? current_knowledge - previous_knowledge
                          : 0u;
    double denominator = (double)gained + learning->learning_rate;
    double reward = (gained > 0u && denominator > 0.0) ? (double)gained / denominator : 0.0;

    learning->last_reward = reward;
    if (reward >= SUCCESS_THRESHOLD) {
        ++learning->successful_updates;
        learning->learning_rate *= 0.99;
        return true;
    }

    return false;
}

static void print_iteration(unsigned iteration, const SystemState *state) {
    printf("Iteration %u: observations=%u knowledge=%u vision=%ux%u vocabulary=%u "
           "objects=%u tokens=%u reward=%.2f learning_rate=%.4f\n",
           iteration, state->learning.observations, state->reasoning.knowledge_base_size,
           state->vision.image_width, state->vision.image_height,
           state->language.vocabulary_size, state->vision.detected_objects,
           state->language.tokens_generated, state->learning.last_reward,
           state->learning.learning_rate);
}

static void run_system(SystemState *state) {
    unsigned iteration = 0u;

    while (iteration < MAX_ITERATIONS &&
           state->learning.successful_updates < MAX_RETRIES) {
        unsigned previous_knowledge = state->reasoning.knowledge_base_size;

        ++iteration;
        gather_data(&state->environment, iteration);
        update_vision(&state->vision, &state->environment);
        update_reasoning(&state->reasoning, &state->vision);
        update_language(&state->language, &state->reasoning, &state->environment);

        bool improved = update_learning(&state->learning, previous_knowledge,
                                        state->reasoning.knowledge_base_size);

        print_iteration(iteration, state);

        if (!improved) {
            puts("AIMA self-improvement cycle converged.");
            return;
        }
    }
}

int main(void) {
    SystemState state = {
        .learning = { .learning_rate = 0.1, .last_reward = 0.0,
                      .observations = 0u, .successful_updates = 0u },
        .reasoning = { .knowledge_base_size = 0u, .inferences = 0u },
        .vision = { .image_width = 0u, .image_height = 0u, .detected_objects = 0u },
        .language = { .vocabulary_size = 0u, .tokens_generated = 0u, .last_output = {0} },
        .environment = { .vision_signal = 0u, .language_input = {0} },
    };

    puts("AIMA modular architecture prototype");
    puts("Status: deterministic module-integration demonstration; not a trained AI system.");

    run_system(&state);

    puts("AIMA prototype completed successfully.");
    return 0;
}
