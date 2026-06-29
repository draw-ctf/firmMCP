import os
from pathlib import Path
from dotenv import load_dotenv

load_dotenv(dotenv_path=Path(__file__).resolve().parents[2] / ".env")

# Milvus configuration
MILVUS_HOST = os.getenv("MILVUS_HOST", "localhost")
MILVUS_PORT = int(os.getenv("MILVUS_PORT", "19530"))

# Embedding model configuration
EMBEDDING_MODEL = os.getenv("EMBEDDING_MODEL", "all-MiniLM-L6-v2")  # Default to all-MiniLM-L6-v2
VECTOR_DIMENSION = int(os.getenv("VECTOR_DIMENSION", "384"))  # Default to 384 for all-MiniLM-L6-v2

# Collection names
KNOWLEDGE_COLLECTION = os.getenv("KNOWLEDGE_COLLECTION", "knowledge_store")
FAQ_COLLECTION = os.getenv("FAQ_COLLECTION", "faq_store")

# LLM configuration (OpenAI-compatible)
OPENAI_API_KEY = os.getenv("OPENAI_API_KEY", "")
OPENAI_API_BASE = os.getenv("OPENAI_API_BASE", "")
OPENAI_MODEL = os.getenv("OPENAI_MODEL", "")
OPENAI_EXTRA_BODY = os.getenv("OPENAI_EXTRA_BODY", "")

# RAG defaults
DEFAULT_CHUNK_SIZE = int(os.getenv("DEFAULT_CHUNK_SIZE", "1000"))
DEFAULT_CHUNK_OVERLAP = int(os.getenv("DEFAULT_CHUNK_OVERLAP", "200"))
MAX_SEARCH_RESULTS = int(os.getenv("MAX_SEARCH_RESULTS", "5"))

# Fields
TEXT_FIELD = "text"
VECTOR_FIELD = "embedding"
FAQ_QUESTION_FIELD = "question"
FAQ_ANSWER_FIELD = "answer"
METADATA_FIELD = "metadata" 
