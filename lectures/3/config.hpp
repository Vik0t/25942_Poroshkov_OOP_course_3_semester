#pragma once
#include "converters.hpp"
#include "wav.hpp"
#include <charconv>
#include <map>
#include <sstream>
#include <vector>

using Args = std::vector<std::string>;
using Source = std::unique_ptr<Stream>;

inline int parseNumber(const std::string& text) {
    int n;
    const char* end = text.data() + text.size();
    std::from_chars_result r = std::from_chars(text.data(), end, n);
    if (r.ec != std::errc() || r.ptr != end || n < 0) throw ConfigError("Bad number " + text);
    return n;
}

class Factory {
public:
    virtual ~Factory() = default;
    virtual std::string help() const = 0;
    virtual Source create(Source input, const Args& args, const Args& paths) const = 0;
};

class MuteFactory : public Factory {
public:
    std::string help() const override { return "mute start end : silence interval in seconds"; }

    Source create(Source input, const Args& args, const Args&) const override {
        if (args.size() != 2) throw ConfigError(help());
        int from = parseNumber(args[0]);
        int to = parseNumber(args[1]);
        if (to < from) throw ConfigError(help());
        return std::make_unique<Mute>(std::move(input), from, to);
    }
};

class MixFactory : public Factory {
public:
    std::string help() const override { return "mix $n [offset] : average with input n from offset seconds (default 0)"; }

    Source create(Source input, const Args& args, const Args& paths) const override {
        if (args.empty() || args.size() > 2 || args[0][0] != '$') throw ConfigError(help());
        std::size_t n = parseNumber(args[0].substr(1));
        if (!n || n > paths.size()) throw ConfigError("Unknown input " + args[0]);
        int offset = args.size() == 2 ? parseNumber(args[1]) : 0;
        return std::make_unique<Mix>(std::move(input), std::make_unique<WavInput>(paths[n-1]), offset);
    }
};

class VolumeFactory : public Factory {
public:
    std::string help() const override { return "volume percent : scale amplitude, 100 keeps the original level"; }

    Source create(Source input, const Args& args, const Args&) const override {
        if (args.size() != 1) throw ConfigError(help());
        return std::make_unique<Volume>(std::move(input), parseNumber(args[0]));
    }
};

class Config {
    std::map<std::string, std::unique_ptr<Factory>> factories;

public:
    Config() {
        factories["mute"] = std::make_unique<MuteFactory>();
        factories["mix"] = std::make_unique<MixFactory>();
        factories["volume"] = std::make_unique<VolumeFactory>();
    }

    void help(std::ostream& out) const {
        out << "sound_processor -c config.txt output.wav input1.wav [input2.wav ...]\n";
        for (const std::pair<const std::string, std::unique_ptr<Factory>>& entry : factories) {
            out << entry.second->help() << '\n';
        }
    }

    Source load(const std::string& path, Source input, const Args& paths) const {
        std::ifstream file(path);
        if (!file) throw FileError(path);
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream in(line);
            std::string name, word;
            if (!(in >> name) || name[0] == '#') continue;
            if (!factories.count(name)) throw ConfigError("Unknown converter " + name);
            Args args;
            while (in >> word) args.push_back(word);
            input = factories.at(name)->create(std::move(input), args, paths);
        }
        if (file.bad()) throw FileError(path);
        return input;
    }
};
