# Ask questions about your documents, offline

Retrieval-augmented generation in about 30 lines of Python: index a folder, find the
passages that answer a question, and have a local LLM answer from them. The embedding
model, the search index and the LLM all run in your process; nothing leaves the machine.

```bash
cd python-document-qa
pip install kjarni
python ask.py
python ask.py "Can I buy a new monitor for 250 euros?"
python ask.py "Is there a gym membership?"
```

```
indexed 4 chunks from 3 files
Q: How many vacation days can I carry over?
A: You can carry over up to five unused vacation days into the next year.
sources: time-off.md, remote-work.md

Q: Can I buy a new monitor for 250 euros?
A: Yes, equipment under 300 euros, such as a keyboard or headphones, can be bought without approval.
sources: expenses.md, remote-work.md, time-off.md

Q: Is there a gym membership?
A: The documents don't say.
sources: time-off.md, remote-work.md
```

`docs/` is a made-up company handbook. Point `Indexer().create` at your own folder: it
reads text, Markdown, HTML, PDF and source code, and later runs reuse the saved index
(delete `docs.kjidx` after changing the files). The search is hybrid, by meaning and by
keyword, so "monitor" finds the equipment rule even though the handbook never says
"monitor".

The answers come from `qwen2.5-1.5b-instruct` (about 3 GB). It quotes the documents well
but reasons weakly: asked whether you can work from Spain for two months, it can answer
yes and quote the four-week limit in the same sentence. For questions like that, change
the model name in `ask.py` to a larger one; `kjarni model list` shows them.

**Models:** [all-MiniLM-L6-v2](https://huggingface.co/sentence-transformers/all-MiniLM-L6-v2) for search and [Qwen2.5 1.5B Instruct for Kjarni](https://huggingface.co/kjarni-ai/Qwen2.5-1.5B-Instruct) for answers

**Write-ups:** [RAG in C#](https://kjarni.ai/blog/ragincsharp/) walks through the same
pipeline, and [a local MCP server](https://kjarni.ai/blog/local-mcp-server-search-files/)
lets Claude or another assistant search your files the same way.
