import sys
from pathlib import Path

from kjarni import Chat, Indexer, Searcher

question = " ".join(sys.argv[1:]) or "How many vacation days can I carry over?"
index = "docs.kjidx"

# Index the folder once; later runs reuse the index.
if not Path(index).exists():
    stats = Indexer(quiet=True).create(index, ["docs"])
    print(f"indexed {stats.documents_indexed} chunks from {stats.files_processed} files")

# Find the passages that answer the question, by meaning and by keywords.
hits = Searcher(quiet=True).search(index, question, top_k=3)
context = "\n\n".join(f"[{Path(h.metadata['source']).name}]\n{h.text}" for h in hits)

chat = Chat(
    "qwen2.5-1.5b-instruct",
    system_prompt="Answer the question in one or two sentences, using only the documents given. "
    "If they do not answer it, reply exactly: The documents don't say.",
    quiet=True,
)
print(f"Q: {question}")
print("A:", chat.send(f"Documents:\n\n{context}\n\nQuestion: {question}", do_sample=False))
print("sources:", ", ".join(dict.fromkeys(Path(h.metadata["source"]).name for h in hits)))
