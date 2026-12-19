use axum::{Router, body::Body, http::{Request, Response}};
use http_body_util::BodyExt;
use tower::ServiceExt;
async fn request(app: &Router, method: &str, path: &str, body: &str) -> Response<Body> {
    let request = Request::builder().method(method).uri(path).header("content-type", "application/json")
        .body(Body::from(body.to_owned())).unwrap();
    let response=app.clone().oneshot(request).await.unwrap();
    response
}
async fn successful_json(response: Response<Body>) -> serde_json::Value {
    assert_eq!(response.status().as_u16(),200,"成功查询必须返回200");
    json(response).await
}
async fn json(response: Response<Body>) -> serde_json::Value {
    assert!(response.status().is_success() || response.status().is_client_error());
    let bytes = response.into_body().collect().await.unwrap().to_bytes();
    serde_json::from_slice(&bytes).unwrap()
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = lesson::app();
    let created = request(&app, "POST", "/tasks", r#"{"title":"read"}"#).await;
    assert_eq!(created.status().as_u16(), 201);
    assert_eq!(created.headers()["content-type"], "application/json");
    let first = json(created).await;
    assert_eq!(first, serde_json::json!({"id":1,"title":"read","done":false}));
    assert_eq!(successful_json(request(&app, "GET", "/tasks/1", "").await).await, first);
    let second = request(&app, "POST", "/tasks", r#"{"title":"write"}"#).await;
    assert_eq!(second.status().as_u16(),201);
    assert_eq!(json(second).await["id"], 2);
    let changed = request(&app, "PATCH", "/tasks/1", r#"{"title":"review","done":true}"#).await;
    assert_eq!(changed.status().as_u16(), 200);
    let changed = json(changed).await;
    assert_eq!(changed, serde_json::json!({"id":1,"title":"review","done":true}));
    assert_eq!(successful_json(request(&app, "GET", "/tasks/1", "").await).await, changed);
    let rows = successful_json(request(&app, "GET", "/tasks", "").await).await;
    assert_eq!(rows[0]["id"], 1);
    assert_eq!(rows[1]["id"], 2);
    assert_eq!(successful_json(request(&app, "GET", "/tasks?limit=1", "").await).await.as_array().unwrap().len(), 1);
    println!("created=1,2 updated=1 list_sorted=true");
    let deleted = request(&app, "DELETE", "/tasks/1", "").await;
    assert_eq!(deleted.status().as_u16(), 204);
    assert!(deleted.into_body().collect().await.unwrap().to_bytes().is_empty());
    let not_found = request(&app, "GET", "/tasks/1", "").await;
    assert_eq!(not_found.status().as_u16(), 404, "删除后必须查不到任务");
    assert_eq!(json(not_found).await["error"], "task missing");
    let rows = successful_json(request(&app, "GET", "/tasks", "").await).await;
    assert_eq!(rows.as_array().unwrap().len(), 1);
    assert_eq!(rows[0]["id"], 2);
    println!("deleted=1 remaining=2");
}
