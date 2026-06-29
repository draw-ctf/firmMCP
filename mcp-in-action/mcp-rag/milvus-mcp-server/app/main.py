import argparse
import os
import asyncio
import signal
import sys
from loguru import logger
from app.utils.logging import get_logger
from app.mcp_server import MilvusMCPServer

# Configure logging
logger = get_logger()

# Global server instance for graceful shutdown
mcp_server = None
# Flag to indicate initialization completion
initialization_complete = False

def clean_env_vars():
    """Clean specific environment variables that might be malformed."""
    # Clean HF_ENDPOINT if it contains backticks or extra spaces
    hf_endpoint = os.environ.get("HF_ENDPOINT")
    if hf_endpoint:
        cleaned = hf_endpoint.strip()
        if len(cleaned) >= 2 and cleaned[0] in ("`", '"', "'") and cleaned[-1] == cleaned[0]:
            cleaned = cleaned[1:-1].strip()
        
        if cleaned != hf_endpoint:
            os.environ["HF_ENDPOINT"] = cleaned
            logger.info(f"Cleaned malformed HF_ENDPOINT: {hf_endpoint} -> {cleaned}")

async def initialize_server():
    """Initialize MCP server instance"""
    global mcp_server, initialization_complete
    
    # Clean environment variables
    clean_env_vars()
    
    # Create MCP server instance and initialize it
    mcp_server = MilvusMCPServer()
    
    # Indicate that initialization is complete
    initialization_complete = True
    logger.info("MCP server initialization complete")
    
    # Return initialized server
    return mcp_server

def handle_shutdown(sig, frame):
    """Handle graceful shutdown on signals"""
    logger.info(f"Received signal {sig}, shutting down MCP server...")
    if mcp_server:
        # Close any open connections
        logger.info("Closing MCP server connections...")
        try:
            if getattr(mcp_server, "milvus_service", None):
                mcp_server.milvus_service.close()
        except Exception as e:
            logger.error(f"Error during shutdown: {e}")
    sys.exit(0)

def run_http_mode(server):
    """Run server in HTTP mode"""
    # Get server port from environment variable or use default
    port = int(os.getenv("PORT", "8080"))
    host = os.getenv("HOST", "0.0.0.0")
    
    server.run_http(host=host, port=port)

def run_stdio_mode(server):
    """Run server in stdio mode"""
    server.run_stdio()

def start_server():
    """Start the MCP server with proper initialization"""
    # Parse command line arguments
    parser = argparse.ArgumentParser(description="Milvus MCP Server")
    parser.add_argument("--transport", default="sse", choices=["sse", "stdio"], help="Transport mode (sse or stdio)")
    args = parser.parse_args()

    # Register signal handlers for graceful shutdown
    signal.signal(signal.SIGINT, handle_shutdown)
    signal.signal(signal.SIGTERM, handle_shutdown)
    
    # Get server settings
    loop = asyncio.new_event_loop()
    asyncio.set_event_loop(loop)
    
    try:
        # Initialize server
        mcp_server = loop.run_until_complete(initialize_server())
        
        # Run server based on transport mode
        if args.transport == "stdio":
            run_stdio_mode(mcp_server)
        else:
            run_http_mode(mcp_server)
            
    except Exception as e:
        logger.error(f"Error starting server: {e}")
        sys.exit(1)

if __name__ == "__main__":
    start_server() 
