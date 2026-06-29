from typing import Dict, List, Any, Optional
from pydantic import BaseModel, Field

class KnowledgeContent(BaseModel):
    """The document stored in knowledge store for later retrieval."""
    content: str = Field(..., description="a natural language document content")
    meta_data: Dict[str, Any] = Field(default_factory=dict, description="a dictionary with strings as keys, which can store some meta data related to this document")


class FAQContent(BaseModel):
    """The document stored in FAQ store for later retrieval."""
    question: str = Field(..., description="a natural language document content")
    answer: str = Field(..., description="a natural language document content") 