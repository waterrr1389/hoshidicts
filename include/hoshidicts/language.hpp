#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// min_rewrite and max_rewrite bound how many trailing characters of the
// variant a deinflection may rewrite; a deinflection outside them is not
// looked up. The defaults accept every deinflection.
struct TextVariant {
  std::string text;
  int steps = 0;
  size_t min_rewrite = 0;
  size_t max_rewrite = SIZE_MAX;
};

struct TransformGroup {
  std::string name;
  std::string description;
};

enum class TraceSource : uint8_t { Algorithm, Dictionary, Both };

struct TraceCandidate {
  std::string deinflected;
  int preprocessor_steps = 0;
  TraceSource source = TraceSource::Algorithm;
  std::vector<TransformGroup> trace;
};

struct DeinflectionResult {
  std::string text;
  uint32_t conditions = 0;
  std::vector<TraceCandidate> trace_candidates;
};

class LanguageProcessor {
 public:
  virtual ~LanguageProcessor() = default;

  virtual std::string_view id() const = 0;
  // next_char is the character following text in the scanned string, 0 at
  // its end.
  virtual std::vector<TextVariant> preprocess(const std::string& text, char32_t next_char) const = 0;
  virtual std::vector<DeinflectionResult> deinflect(const std::string& text) const = 0;
  virtual std::vector<TextVariant> postprocess(const std::string& text) const = 0;
  virtual uint32_t pos_to_conditions(const std::vector<std::string>& part_of_speech) const = 0;
};

namespace language {
const LanguageProcessor& get(std::string_view id);
}
