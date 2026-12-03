from openai import OpenAI

# kjarni serve speaks the OpenAI API; the key is only checked when the server has one.
client = OpenAI(base_url="http://127.0.0.1:8080/v1", api_key="unused")

reply = client.chat.completions.create(
    model="qwen2.5-1.5b-instruct",
    messages=[{"role": "user", "content": "What is the capital of Iceland? Answer in one word."}],
)
print("chat:", reply.choices[0].message.content)

print("stream: ", end="")
stream = client.chat.completions.create(
    model="qwen2.5-1.5b-instruct",
    messages=[{"role": "user", "content": "Write a haiku about the sea."}],
    stream=True,
)
for chunk in stream:
    print(chunk.choices[0].delta.content or "", end="", flush=True)
print()

embeddings = client.embeddings.create(model="minilm-l6-v2", input=["reset my password", "change my login"])
a, b = (e.embedding for e in embeddings.data)
print(f"embeddings: {len(a)} dimensions, cosine {sum(x * y for x, y in zip(a, b)):.4f}")

with open("asr_en.wav", "rb") as audio:
    transcript = client.audio.transcriptions.create(model="whisper-small", file=audio)
print("transcription:", transcript.text)
