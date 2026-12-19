use axum::{Router, body::Body, http::{Request, StatusCode}, routing::post};
use tower::ServiceExt;
async fn create(body: String) -> (StatusCode, String) { (StatusCode::CREATED, body) }
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new().route("/tasks", post(create));
    let request = Request::builder().method("POST").uri("/tasks")
        .header("content-type", "application/json").body(Body::from(r#"{"id":1}"#)).unwrap();
    println!("method={} target={} media={}", request.method(), request.uri(), request.headers()["content-type"].to_str().unwrap());
    let response = app.oneshot(request).await.unwrap();
    println!("status={}", response.status().as_u16());
}
