use std::sync::{Arc, atomic::{AtomicUsize, Ordering}};
use axum::{Router, Json, extract::{State, rejection::JsonRejection}, body::Body, http::{Request, StatusCode}, routing::post};
use serde::Deserialize;
use tower::ServiceExt;
#[derive(Deserialize)]
struct Input { count: u32 }
#[derive(Clone)]
struct Calls { plain: Arc<AtomicUsize>, caught: Arc<AtomicUsize> }
async fn plain(State(calls): State<Calls>, Json(input): Json<Input>) -> String {
    calls.plain.fetch_add(1, Ordering::Relaxed);
    input.count.to_string()
}
async fn caught(State(calls): State<Calls>, input: Result<Json<Input>, JsonRejection>) -> (StatusCode, String) {
    calls.caught.fetch_add(1, Ordering::Relaxed);
    match input { Ok(Json(value)) => (StatusCode::OK, value.count.to_string()), Err(_) => (StatusCode::UNPROCESSABLE_ENTITY, String::from("input-rejected")) }
}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let calls = Calls { plain: Arc::new(AtomicUsize::new(0)), caught: Arc::new(AtomicUsize::new(0)) };
    let app = Router::new().route("/plain", post(plain)).route("/caught", post(caught)).with_state(calls.clone());
    let first_body = "{";
    for (label, body) in [("first", first_body), ("second", "{\"count\":3}"), ("typed", "{\"count\":\"bad\"}")] {
        for path in ["/plain", "/caught"] {
            let response = app.clone().oneshot(Request::builder().method("POST").uri(path).header("content-type", "application/json").body(Body::from(body)).unwrap()).await.unwrap();
            println!("{label} {path}: status={} plain={} caught={}", response.status().as_u16(), calls.plain.load(Ordering::Relaxed), calls.caught.load(Ordering::Relaxed));
        }
    }
}
