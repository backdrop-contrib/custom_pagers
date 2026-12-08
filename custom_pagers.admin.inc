<?php
/**
 * @file
 * Admin functionality for the custom pagers module.
 */

/**
 * Lists all current custom pagers, and provides a link to the edit page.
 *
 * @return string
 *   A themed table containing the custom pagers.
 */
function custom_pagers_page() {
  $pagers = _custom_pagers_load_all_pagers(TRUE);

  $header = array(t('Title'), t('View to generate content list'), t('Visibility'), '');

  $rows = array();
  foreach ($pagers as $pager) {
    $row = array();
    $row[] = $pager->title;
    $row[] = t('%view_name view, %view_display display', array('%view_name' => $pager->view, '%view_display' => $pager->view_display));
    $row[] = t('%node_type nodes', array('%node_type' => implode(', ', $pager->node_types)));
    $operations = array(
      '#type' => 'operations',
      '#links' => array(
        'edit' => array(
          'title' => t('Edit'),
          'href' => 'admin/structure/custom_pagers/edit/' . $pager->machine_name,
        ),
      ),
    );
    $row[] = backdrop_render($operations);
    $rows[] = $row;
  }
  if (count($rows) == 0) {
    $rows[] = array(array(
      'data' => t('No custom pagers have been defined.'),
      'colspan' => 4,
    ));
  }

  $rows[] = array(array(
    'data' => l(t('Add a new custom pager'), 'admin/structure/custom_pagers/add'),
    'colspan' => 4,
  ));

  return theme('table', array('header' => $header, 'rows' => $rows));
}


/**
 * Displays an edit form for a custom pager record.
 */
function custom_pagers_form($form, &$form_state, $machine_name = NULL) {
  if (isset($machine_name) && $pager = _custom_pagers_load_pager($machine_name)) {
    $form['machine_name'] = array(
      '#type' => 'hidden',
      '#value' => $machine_name,
    );
  }

  $form['title'] = array(
    '#type' => 'textfield',
    '#title' => t('Title'),
    '#required' => TRUE,
    '#default_value' => $pager->title ?? '',
  );

  $form['machine_name'] = array(
    '#type' => 'machine_name',
    '#default_value' => $machine_name ?? '',
    '#maxlength' => 128,
    '#machine_name' => array(
      'source' => !empty($machine_name) ? array('machine_name') : array('title'),
      'exists' => '_custom_pagers_load_pager',
    ),
    '#disabled' => !empty($machine_name),
    '#description' => t('A unique machine-readable name for this pager. It must only contain lowercase letters, numbers, and underscores.'),
  );

  $form['position'] = array(
    '#type' => 'select',
    '#title' => t('Pager position'),
    '#required' => TRUE,
    '#options' => array(
      'top' => t("Above the node's body"),
      'bottom' => t("Below the node's body"),
      'both' => t("Both above and below the node's body"),
      'block' => t("In a block"),
    ),
    '#description' => t(''),
    '#default_value' => $pager->position ?? NULL,
  );

  $form['visibility'] = array(
    '#type' => 'fieldset',
    '#collapsible' => FALSE,
    '#collapsed' => FALSE,
    '#title' => t('Pager visibility'),
  );

  $form['visibility']['node_types'] = array(
    '#type' => 'select',
    '#title' => t('Content type(s)'),
    '#required' => TRUE,
    '#multiple' => TRUE,
    '#options' => node_type_get_names(),
    '#description' => t('Select the content type(s) this custom pager will apply to.'),
    '#default_value' => !empty($pager->node_types) ? explode(',', $pager->node_types) : NULL,
  );

  $form['node_list'] = array(
    '#type' => 'fieldset',
    '#collapsible' => FALSE,
    '#collapsed' => FALSE,
    '#title' => t('Pager content list'),
    '#description' => t('Determine which View should be used to generate the list of content for this pager.'),
  );

  $view_options = array();
  $view_displays = array();
  $view_displays_all = array();

  $all_views = views_get_all_views();
  foreach ($all_views as $view) {
    // Only views that have fields will work for our purpose.
    if (!empty($view->display['default']->display_options['fields']) && $view->base_table == 'node') {
      $view_options[$view->name] = $view->name;
      $view_displays[$view->name] = array_combine(array_keys($view->display), array_keys($view->display));
      $view_displays_all = array_merge($view_displays_all ?? array(), $view_displays[$view->name]);
    }
  }

  $form['node_list']['view'] = array(
    '#type' => 'select',
    '#title' => t('Use a view'),
    '#required' => TRUE,
    '#options' => $view_options,
    '#description' => t('The view used to populate the pager. The nodes will appear in the pager in the same order they are displayed in the view.'),
    '#default_value' => $pager->view ?? NULL,
  );

  // Update this list on the fly when the view selection changes.
  $form['#attached']['js'][] = backdrop_get_path('module', 'custom_pagers') . '/js/custom_pagers.admin.js';
  $form['node_list']['view_display_options'] = array(
    '#type' => 'hidden',
    '#attributes' => array(
      'id' => 'edit-view-display-options',
      'data-view-display-options' => json_encode($view_displays),
    ),
  );
  $form['node_list']['view_display'] = array(
    '#type' => 'select',
    '#title' => t('View display'),
    '#required' => FALSE,
    '#options' => $view_displays_all,
    '#description' => t('The display of the selected view to use for the pager, from which the filters will be taken.'),
    '#default_value' => $pager->view_display ?? NULL,
  );

  $form['node_list']['args'] = array(
    '#type' => 'textarea',
    '#title' => t('View arguments'),
    '#required' => FALSE,
    '#description' => t('A return-delimited list of arguments to pass into the selected view.'),
    '#default_value' => $pager->args ?? '',
  );
  $form['node_list']['arg_tokens'] = array(
    '#theme' => 'token_tree',
    '#token_types' => array('node'),
    '#global_types' => FALSE,
    '#dialog' => TRUE,
  );

  $form['node_list']['reverse_list'] = array(
    '#type' => 'checkbox',
    '#title' => t('Reverse the list of nodes'),
    '#return_value' => 1,
    '#description' => t("The natural list view ordering for an archive is the opposite of the natural 'previous/next' order for a pager. As such, reversing the pager list is useful when using a single view for paging and other sorted lists (pages, blocks, etc)."),
    '#default_value' => $pager->reverse_list ?? 0,
  );

  $form['buttons']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Submit'),
  );
  if ($machine_name) {
    $form['buttons']['delete'] = array(
      '#type' => 'submit',
      '#value' => t('Delete'),
      '#attributes' => array('class' => array('button-danger')),
    );
  }

  return $form;
}

/**
 * Form submission handler for the custom pagers form.
 *
 * @param array $form
 *   The form array.
 * @param array $form_state
 *   The form state array containing submitted values.
 */
function custom_pagers_form_submit(&$form, &$form_state) {
  if ($form_state['values']['op'] == t('Delete')) {
    _custom_pagers_delete_pager($form_state['values']['machine_name']);
  }
  else {
    $pager = (object) $form_state['values'];
    $pager->node_types = implode(',', $pager->node_types ?? []);
    _custom_pagers_save_pager($pager);
  }
  $form_state['redirect'] = 'admin/structure/custom_pagers';
}
