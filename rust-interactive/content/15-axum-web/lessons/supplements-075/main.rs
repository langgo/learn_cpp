use axum::{Router, body::Body, http::Request, routing::get};
use tower::ServiceExt;
use std::panic::AssertUnwindSafe;

async fn a_missing() -> &'static str { "a missing" }
async fn b_missing() -> &'static str { "b missing" }

fn merged_with_both() -> Router {
    let a = Router::new().route("/a", get(|| async { "a" })).fallback(a_missing);
    let b = Router::new().route("/b", get(|| async { "b" })).fallback(b_missing);
    a.merge(b)
}

fn merged_with_one() -> Router {
    let a = Router::new().route("/a", get(|| async { "a" })).fallback(a_missing);
    let b = Router::new().route("/b", get(|| async { "b" }));
    a.merge(b)
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let both = std::panic::catch_unwind(AssertUnwindSafe(merged_with_both)).is_ok();
    println!("both_ok={both}");
    let app = merged_with_one();
    let response = app.oneshot(Request::get("/missing").body(Body::empty()).unwrap()).await.unwrap();
    let status = response.status().as_u16();
    let body = axum::body::to_bytes(response.into_body(), 64).await.unwrap();
    println!("status={status} body={}", std::str::from_utf8(&body).unwrap());
}
