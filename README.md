# Jarvis – Voice-Activated AI Assistant

A personal AI assistant built in C++ and heavily inspired by J.A.R.V.I.S. from *Iron Man*. The goal of the project is to create a voice-controlled assistant that can interact naturally, understand requests, retrieve information, and perform actions through speech.

Combining speech recognition, local large language model inference, and text-to-speech, Jarvis provides a conversational interface for interacting with information and the local system.

## Features

- **Voice Activation:** Responds to either "Hey Jarvis" or "Jarvis" as wake phrases to initiate voice interactions.
- **Speech Recognition:** Uses Whisper to convert spoken requests into text.
- **Natural Language Understanding:** Runs Mistral-7B locally through llama.cpp to interpret natural-language requests and determine the appropriate actions.
- **Voice Synthesis:** Generates spoken responses using an ONNX-based voice model, giving Jarvis a voice inspired by the Iron Man assistant.
- **Current Date & Time:** Retrieves current date and time information.
- **Google Search:** Uses Google APIs to search for information and answer questions using retrieved results.
- **Application Launching:** Can launch configured desktop applications.

## How It Works

Jarvis combines speech recognition, local LLM inference, and a structured command-processing system to translate natural language into executable actions and conversational responses.

The general workflow is:

1. **Wake Word Detection:** Listens for either "Hey Jarvis" or "Jarvis" to initiate an interaction.
2. **Speech-to-Text:** Whisper converts the user's spoken request into text.
3. **Request Interpretation:** Mistral-7B processes the request through llama.cpp and determines the appropriate function and parameters.
4. **Action Execution:** The resulting structured command is parsed and dispatched to the corresponding C++ function.
5. **Response Generation:** Results from the executed function are passed back to the LLM, which generates a natural-language response.
6. **Text-to-Speech:** The response is converted into speech using an ONNX-based voice model.

This approach separates language understanding from action execution, allowing additional commands and integrations to be implemented without changing the underlying language-processing pipeline.

## Technologies

| Technology | Purpose |
|---|---|
| C++ | Core application and command execution |
| llama.cpp | Local LLM inference |
| Mistral-7B | Natural language understanding and response generation |
| Whisper | Speech recognition |
| ONNX | Voice synthesis model |
| Google APIs | Web search and information retrieval |
| libcurl | HTTP requests and retrieving API responses |
| nlohmann/json | JSON parsing and data handling |
| SDL | Visual interface |
| Visual Studio | Development environment |

## Example Commands

| Request | Action |
|---|---|
| "Hey Jarvis, what time is it?" | Retrieves the current time |
| "Jarvis, what's today's date?" | Retrieves the current date |
| "Hey Jarvis, search Google for..." | Searches the web for information |
| "Jarvis, open Fortnite" | Launches Fortnite |

*Available commands depend on the currently implemented function handlers. Additional integrations can be added to extend the assistant's capabilities.*

## Project Structure

The project is developed in C++ and includes a Visual Studio solution and source code. Core functionality is organized around speech recognition, language model inference, command processing, action execution, and voice synthesis.

## Build & Dependencies

**Development Environment:** Windows / Visual Studio

The repository includes the Visual Studio solution and source code. Some external dependencies and model files must be obtained separately.

The project currently relies on:

- Whisper and its associated dependencies.
- llama.cpp and the Mistral-7B model files.
- An ONNX voice model for speech synthesis.
- libcurl for HTTP requests.
- nlohmann/json for JSON parsing.
- SDL for the visual interface.
- Google API credentials for search functionality.

The current Visual Studio solution contains machine-specific dependency paths. Building on another machine requires updating the project configuration to point to the appropriate local dependency locations.

A fully portable build configuration and dependency setup are not currently provided.

## Project Status

Jarvis is a personal project exploring practical applications of large language models, speech recognition, and natural language processing.

The core voice interaction and command execution pipeline is implemented, with support for date and time queries, Google searches, and launching configured applications. The project is designed to be extensible, allowing additional functionality and integrations to be added over time.