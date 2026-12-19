use axum::{
    Json, Router, body::Body,
    http::{HeaderValue, Request, header},
    middleware::{self, Next},
    response::Response,
    routing::{get, post},
};
use serde::{Deserialize, Serialize};
use tower::ServiceExt;
use http_body_util::BodyExt;
#[derive(Deserialize, Serialize)]
struct Item { title: String }
async fn echo(Json(item): Json<Item>) -> Json<Item> { Json(item) }
async fn mark_echo(request: Request<Body>, next: Next) -> Response {
    let mut response = next.run(request).await;
    let headers = response.headers_mut();
    headers.insert("x-echo-route", HeaderValue::from_static("yes"));
    headers.append(header::SET_COOKIE, HeaderValue::from_static("view=compact; Path=/"));
    headers.append(header::SET_COOKIE, HeaderValue::from_static("rows=20; Path=/"));
    response
}
#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new()
        .route("/echo", post(echo))
        .route_layer(middleware::from_fn(mark_echo))
        .route("/status", get(|| async { "ok" }));
    let request = Request::builder().method("POST").uri("/echo").header("content-type", "application/json")
        .body(Body::from(r#"{"title":"test"}"#)).unwrap();
    let response = app.clone().oneshot(request).await.unwrap();
    assert_eq!(response.status().as_u16(), 200);
    assert_eq!(response.headers().get("x-echo-route").unwrap(), "yes");
    println!("echo marked=true");
    let cookies: Vec<_> = response.headers().get_all(header::SET_COOKIE).iter()
        .map(|value| value.to_str().unwrap())
        .collect();
    assert_eq!(cookies, ["view=compact; Path=/", "rows=20; Path=/"]);
    println!("cookies={}", cookies.len());
    let bytes = response.into_body().collect().await.unwrap().to_bytes();
    let item: Item = serde_json::from_slice(&bytes).unwrap();
    println!("title={}", item.title);
    for (path, media, body, expected) in [("/echo", "text/plain", r#"{"title":"x"}"#, 415),
        ("/echo", "application/json", r#"{"title":1}"#, 422), ("/missing", "application/json", "{}", 404)] {
        let request = Request::builder().method("POST").uri(path).header("content-type", media).body(Body::from(body)).unwrap();
        let response = app.clone().oneshot(request).await.unwrap();
        assert_eq!(response.status().as_u16(), expected);
        println!("reject={expected}");
        if path == "/missing" {
            assert!(!response.headers().contains_key("x-echo-route"));
        }
    }

    let request = Request::builder().uri("/status").body(Body::empty()).unwrap();
    let response = app.clone().oneshot(request).await.unwrap();
    assert_eq!(response.status().as_u16(), 200);
    assert!(!response.headers().contains_key("x-echo-route"));
    println!("status and missing unmarked");

}
