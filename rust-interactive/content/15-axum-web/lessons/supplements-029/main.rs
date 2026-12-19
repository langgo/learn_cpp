use axum::{Router,body::{Body,to_bytes},http::{Request,StatusCode},routing::get};
use tower::ServiceExt;
async fn hello() -> &'static str { "hello" }
async fn wrong_method() -> (StatusCode, &'static str) {
    (StatusCode::METHOD_NOT_ALLOWED, "method missing")
}
async fn unknown_path() -> (StatusCode, &'static str) {
    (StatusCode::NOT_FOUND, "route missing")
}
async fn show(label: &str, app: &Router) {
    for (method, path) in [
        ("GET", "/hello"), ("HEAD", "/hello"),
        ("POST", "/hello"), ("GET", "/missing"),
    ] {
        let request = Request::builder().method(method).uri(path)
            .body(Body::empty()).unwrap();
        let response = app.clone().oneshot(request).await.unwrap();
        let status = response.status().as_u16();
        let body = to_bytes(response.into_body(), 64).await.unwrap();
        let text = std::str::from_utf8(&body).unwrap();
        println!("{label} {method} {path} {status} {text:?}");
    }
}

#[tokio::main(flavor = "current_thread")]
async fn main(){let method=get(hello);let app=Router::new().route("/hello",method);show("default",&app).await;let custom=Router::new().route("/hello",get(hello).fallback(wrong_method)).fallback(unknown_path);show("custom",&custom).await;}
