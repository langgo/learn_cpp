use axum::{Router, extract::FromRequestParts, http::{request::Parts, StatusCode}, routing::get};
use tower::ServiceExt;
struct RequestLabel(String);
impl<S> FromRequestParts<S> for RequestLabel where S: Send + Sync {
    type Rejection = StatusCode;
    async fn from_request_parts(parts: &mut Parts, _state: &S) -> Result<Self, Self::Rejection> {
        parts.headers.get("x-token").and_then(|v| v.to_str().ok()).map(|v| RequestLabel(v.to_string())).ok_or(StatusCode::UNAUTHORIZED)
    }
}
async fn show(label: RequestLabel) -> String { format!("label={}", label.0) }
fn app() -> Router { Router::new().route("/", get(show)) }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let ok = axum::http::Request::builder().uri("/").header("x-token", "abc").body(axum::body::Body::empty()).unwrap();
    let response = app().oneshot(ok).await.unwrap();
    let status=response.status().as_u16();
    let body=axum::body::to_bytes(response.into_body(),1024).await.unwrap();
    assert_eq!(body.as_ref(),b"label=abc");
    println!("with={status} body={}",std::str::from_utf8(&body).unwrap());
    let missing = axum::http::Request::builder().uri("/").body(axum::body::Body::empty()).unwrap();
    let response = app().oneshot(missing).await.unwrap();
    let status=response.status().as_u16();
    let body=axum::body::to_bytes(response.into_body(),1024).await.unwrap();
    assert!(body.is_empty());
    println!("without={status} body_empty=true");
}
