#include "functions.h"
#include "LLM.h"

#include <chrono>
#include <windows.h>
#include "data.h"


functions::functions() {
	registry = {
		// function name,		{ function ref,	parameters			user question,						what function should return as }
		{"get_time", registryData(getTime,		"location, time",	"what time is it in Japan?",		"get_time(location: \"Japan\", time: \"now\")")},
		{"get_date", registryData(getDate,		"location, time",	"what's todays date?",				"get_date(location: \"current\", time: \"now\")")},
		{"get_weather", registryData(getWeather,"location, time",	"what's the weather?",				"get_weather(location: \"current\", time: \"now\")")},
		{"question", registryData(question,		"question",			"how tall is the average human",	"question(question: \"how tall is the average human\")")},
		{"play_music", registryData(playMusic,	"song",				"play some music",					"play_music(song: \"music\")")},
		{"stop_music", registryData(stopMusic,	"",					"stop the music",					"stop_music()")},
		{"tell_joke", registryData(tellJoke,	"joke",				"tell me a joke",					"tell_joke(joke: \"random\")") },
		{"open_app", registryData(openApp,		"app",					"open fortnite",					"open_app(app: \"fortnite\")") }
	};
}

std::string numberToOrdinal(int n) {
	static const char* ordinals[] = {
		"", "first", "second", "third", "fourth", "fifth", "sixth", "seventh",
		"eighth", "ninth", "tenth", "eleventh", "twelfth", "thirteenth",
		"fourteenth", "fifteenth", "sixteenth", "seventeenth", "eighteenth",
		"nineteenth", "twentieth", "twenty-first", "twenty-second", "twenty-third",
		"twenty-fourth", "twenty-fifth", "twenty-sixth", "twenty-seventh",
		"twenty-eighth", "twenty-ninth", "thirtieth", "thirty-first"
	};
	return ordinals[n];
}

std::string numberToWords(int n) {
	static const char* ones[] = {
		"zero", "one", "two", "three", "four", "five",
		"six", "seven", "eight", "nine", "ten", "eleven",
		"twelve", "thirteen", "fourteen", "fifteen", "sixteen",
		"seventeen", "eighteen", "nineteen"
	};

	static const char* tens[] = {
		"", "", "twenty", "thirty", "forty", "fifty"
	};

	if (n < 20) return ones[n];
	int t = n / 10;
	int o = n % 10;
	if (o == 0) return tens[t];
	return std::string(tens[t]) + "-" + ones[o];
}

std::string functions::getTime(ParsedCommand& cmd) {
	std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
	std::time_t now_c = std::chrono::system_clock::to_time_t(now);
	std::tm* local_time = std::localtime(&now_c);

	// extract hours and minutes
	int hour = local_time->tm_hour;    // 0..23
	int minute = local_time->tm_min;   // 0..59

	bool is_pm = hour >= 12;
	int h12 = hour % 12;
	if (h12 == 0) h12 = 12;

	std::string hourWord = numberToWords(h12);
	std::string minuteWord = (minute == 0) ? "" : numberToWords(minute);
	std::string ampm = is_pm ? "p m" : "a m";

	std::string timeString = "";
	if (minute == 0)
		timeString = hourWord + " " + ampm;
	else
		timeString = hourWord + " " + minuteWord + " " + ampm;

	return LLM::generateResponse(cmd.functionName, timeString);
}

std::string functions::getDate(ParsedCommand& cmd) {
	static const char* months[] = {
		"January", "February", "March", "April", "May", "June",
		"July", "August", "September", "October", "November", "December"
	};

	auto now = std::chrono::system_clock::now();
	std::time_t now_c = std::chrono::system_clock::to_time_t(now);
	std::tm* local_time = std::localtime(&now_c);

	std::string month = months[local_time->tm_mon];
	std::string day = numberToOrdinal(local_time->tm_mday);

	std::string dateString = month + " " + day;
	return LLM::generateResponse(cmd.functionName, dateString);
}

std::string functions::getWeather(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, "72 deg, New york city, sunny");
}

std::string functions::question(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, cmd.parameters["question"], true);
}

std::string functions::playMusic(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, "Now playing" + cmd.parameters["song"]);
}

std::string functions::stopMusic(ParsedCommand& cmd) {
	return LLM::generateResponse(cmd.functionName, "Stopping the music sir");
}

std::string functions::tellJoke(ParsedCommand& cmd) {
	// problem with joks is that it generates joke with multiple lines, and I stop after reaching \n token cause otherwise i just get nonsense
	return "Sorry sir, but I dont currently have any jokes for you yet";
	//return LLM::generateResponse(cmd.functionName, cmd.parameters["joke"]);
}

std::string getAppDirectory(std::string app) {
	// lowercase string
	for (char& c : app)
		c = std::tolower(static_cast<unsigned char>(c));
	return appDirectories[app];
}

std::string functions::openApp(ParsedCommand& cmd) {
	std::string app = cmd.parameters["app"];
	std::string dir = getAppDirectory(app);
	if (dir.empty())
		return LLM::generateResponse(cmd.functionName, app + " was not in your file system");

	ShellExecuteA(NULL, "open", getAppDirectory(app).c_str(), NULL, NULL, SW_SHOWNORMAL);

	return LLM::generateResponse(cmd.functionName, "Opening " + app + " sir");
}