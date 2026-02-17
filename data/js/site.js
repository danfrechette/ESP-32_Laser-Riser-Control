function loadFallback(lib) {
    const s = document.createElement('script');

    if (lib === 'jquery')          s.src = "https://code.jquery.com/jquery-3.7.1.min.js";
    else if (lib === 'bootstrap')  s.src = "https://cdn.jsdelivr.net/npm/bootstrap@5.3.2/dist/js/bootstrap.bundle.min.js";
    else if (lib === 'sweetalert') s.src = "https://cdn.jsdelivr.net/npm/sweetalert2@11/dist/sweetalert2.all.min.js";
    else return;

    document.head.appendChild(s);
}

(function () {
  const html = document.documentElement;

  // Helper to apply theme consistently
  function applyTheme(theme, { persist = true } = {}) {
    const newTheme = theme === 'dark' ? 'dark' : 'light'; // sanitize
    html.setAttribute('data-bs-theme', newTheme);

    const switchInput = document.getElementById('darkModeToggle');
    const switchLabel = document.getElementById('darkModeLabel');
    if (switchInput) switchInput.checked = (newTheme === 'dark');
    if (switchLabel) switchLabel.textContent = newTheme === 'dark' ? 'Light Mode' : 'Dark Mode';

    if (persist) localStorage.setItem('theme', newTheme);
  }

  // Initialize toggle behavior once DOM is ready
  document.addEventListener('DOMContentLoaded', () => {
    const switchInput = document.getElementById('darkModeToggle');
    if (switchInput) {
      switchInput.addEventListener('change', () => {
        applyTheme(switchInput.checked ? 'dark' : 'light', { persist: true });
      });
    }

    $("[id^='toggle'][id$='pswd']").on('click', function () {
      $input = $(this).closest('.input-group').find('input.form-control');
      $label = $(this).closest('.input-group').find('span');

      const hidden = $input.attr('type') === 'password';
      $input.attr('type', hidden ? 'text' : 'password');
      $(this).attr('aria-pressed', String(hidden));
      $label.text(hidden ? 'Hide' : 'Show');
      $input.get(0).focus({ preventScroll: true });
    });
  });

  // When backend config arrives, override using window.cfgSelected.darkModeToggle
  window.addEventListener('config-loaded', () => {
    const cfgVal = window.cfgSelected?.darkModeToggle;

    // Accept boolean or string ('dark' | 'light')
    const theme =
      typeof cfgVal === 'boolean' ? (cfgVal ? 'dark' : 'light') :
      (cfgVal === 'dark' || cfgVal === 'light' ? cfgVal : null);

    if (theme) {
      // Server wins on load; persist to localStorage so the choice sticks on next visit
      applyTheme(theme, { persist: true });
    }
  });
})();

/* ------------------------------------------------------------------------------------------------------*/
function SwalError(message = 'An unexpected error occurred.') {
  Swal.fire({
    icon: 'error',
    title: 'Error',
    text: message,
    timer: 5000,
    showConfirmButton: false,
    customClass: { popup: 'swal-small' }
  });
}

function SwalSuccess(message = 'Preferences saved!') {
  return Swal.fire({
    icon: 'success',
    title: 'Success',
    text: message,
    timer: 1000,
    showConfirmButton: false,
    customClass: { popup: 'swal-small' }
  });
}

function SwalLoading(title = 'Saving…', text = 'Please wait while we save your configuration.') {
  Swal.fire({
    title,
    text,
    allowOutsideClick: false,
    allowEscapeKey: false,
    showConfirmButton: false,
    customClass: { popup: 'swal-small' },
    didOpen: () => Swal.showLoading()
  });
}
/* ------------------------------------------------------------------------------------------------------*/
function parseFloatSafe(id) {
  const el = document.getElementById(id);
  const val = el?.value;
  const num = Number.parseFloat(val);
  return Number.isFinite(num) ? num : null;
}

function parseIntSafe(id) {
  const el = document.getElementById(id);
  const val = el?.value;
  const num = Number.parseInt(val, 10);
  return Number.isFinite(num) ? num : null;
}

function getValue(id) {
  const el = document.getElementById(id);
  return el ? el.value : '';
}


function getStringSafe(id) {
  const el = document.getElementById(id);
  const val = (el && typeof el.value === 'string') ? el.value : '';
  return val.trim();
}


function getChecked(id) {
  const el = document.getElementById(id);
  return !!el?.checked;
}
/* ------------------------------------------------------------------------------------------------------*/
function setValueSafe(id, value) {
  const el = document.getElementById(id);
  if (!el) return;

  el.value = value ?? "";
}

function setSmartSafe(id, value) {
  const el = document.getElementById(id);
  if (!el) return;
  if (el.type === "checkbox") {
    el.checked = !!value;
  } else {
    el.value = value ?? "";
  }
}
/* ------------------------------------------------------------------------------------------------------*/
function validateConfig(payload) {
  const errors = [];

  // Required integers
  const requiredInts = [
    { key: 'stpr_max_speed', label: 'Stepper Max Speed' },
    { key: 'stpr_fst_speed', label: 'Stepper Fast Speed' },
    { key: 'stpr_slw_speed', label: 'Stepper Slow Speed' },
    { key: 'stpr_acc_speed', label: 'Stepper Acceleration' },
    { key: 'stpr_mtr_steps', label: 'Stepper Motor Steps' },
    { key: 'stpr_mtr_mstep', label: 'Stepper Microsteps' },
    { key: 'stpr_thrd_lead', label: 'Thread Lead' },
  ];

  requiredInts.forEach(({ key, label }) => {
    const v = payload[key];
    if (v === null || v === undefined || !Number.isFinite(v)) {
      errors.push(`${label} is required and must be a valid number.`);
    } else if (v < 0) {
      errors.push(`${label} must be ≥ 0.`);
    }
  });

  // Optional: validate floats (if required)
  const floatFields = [
    { key: 'home_z_offset',  label: 'Home Z Offset' },
    { key: 'HomeOffset1Val', label: 'Home Offset 1' },
    { key: 'HomeOffset2Val', label: 'Home Offset 2' },
    { key: 'HomeOffset3Val', label: 'Home Offset 3' },
    { key: 'platformZShift', label: 'Platform Z Shift' },
  ];

  floatFields.forEach(({ key, label }) => {
    const v = payload[key];
    if (v !== null && v !== undefined && !Number.isFinite(v)) {
      errors.push(`${label} must be a valid number if provided.`);
    }
  });

  const stringFields = [
    { key: 'esp32_ssid',     label: 'Esp32 SSID' },
    // { key: 'esp32_hostname', label: 'Esp32 Hostname' },
  ];

  stringFields.forEach(({ key, label }) => {
    const v = payload[key];
    if (!v || v.trim() == '') {
      errors.push(`${label} must not be blank.`);
    }
  });

  return errors;
}

/* ------------------------------------------------------------------------------------------------------*/
async function saveConfig() {

  let powerLabelA = document.getElementById("powerLabelA").value;
  let powerLabelB = document.getElementById("powerLabelB").value;
  let powerLabelC = document.getElementById("powerLabelC").value;
  let powerLabelD = document.getElementById("powerLabelD").value;
  let power_option_A;
  let power_option_B;
  let power_option_C;
  let power_option_D;

  if (!powerLabelA || powerLabelA.length === 0) { power_option_A = true; } 
  else { const el = document.getElementById("power_option_A"); power_option_A = el ? !el.checked : true; }

  if (!powerLabelB || powerLabelB.length === 0) { power_option_B = true; } 
  else { const el = document.getElementById("power_option_B"); power_option_B = el ? !el.checked : true; }

  if (!powerLabelC || powerLabelC.length === 0) { power_option_C = true; } 
  else { const el = document.getElementById("power_option_C"); power_option_C = el ? !el.checked : true; }

  if (!powerLabelD || powerLabelD.length === 0) { power_option_D = true; } 
  else { const el = document.getElementById("power_option_D"); power_option_D = el ? !el.checked : true; }


  const payload = {
    home_z_offset:  parseFloat(document.getElementById("home_z_offset").value),
    HomeOffset1Val: parseFloat(document.getElementById("HomeOffset1Val").value),
    HomeOffset2Val: parseFloat(document.getElementById("HomeOffset2Val").value),
    HomeOffset3Val: parseFloat(document.getElementById("HomeOffset3Val").value),
    platformZShift: parseFloat(document.getElementById("platformZShift").value),

    stpr_max_speed: parseInt(document.getElementById("stpr_max_speed").value),
    stpr_fst_speed: parseInt(document.getElementById("stpr_fst_speed").value),
    stpr_slw_speed: parseInt(document.getElementById("stpr_slw_speed").value),
    stpr_acc_speed: parseInt(document.getElementById("stpr_acc_speed").value),
    stpr_mtr_steps: parseInt(document.getElementById("stpr_mtr_steps").value),
    stpr_mtr_mstep: parseInt(document.getElementById("stpr_mtr_mstep").value),
    stpr_thrd_lead: parseInt(document.getElementById("stpr_thrd_lead").value),

    darkModeToggle: document.getElementById("darkModeToggle").checked,
    power_option_A: power_option_A,
    power_option_B: power_option_B,
    power_option_C: power_option_C,
    power_option_D: power_option_D,

    esp32_ssid:     document.getElementById("esp32_ssid").value,
    esp32_pswd:     document.getElementById("esp32_pswd").value,
    esp32_hostname: document.getElementById("esp32_hostname").value,
    netwrk_ssid:    document.getElementById("netwrk_ssid").value,
    netwrk_pswd:    document.getElementById("netwrk_pswd").value,
    HomeOffset1Lbl: document.getElementById("HomeOffset1Lbl").value,
    HomeOffset2Lbl: document.getElementById("HomeOffset2Lbl").value,
    HomeOffset3Lbl: document.getElementById("HomeOffset3Lbl").value,

    powerLabelA:    powerLabelA,
    powerLabelB:    powerLabelB,
    powerLabelC:    powerLabelC,
    powerLabelD:    powerLabelD,
    pageTitle:      document.getElementById("pageTitle").value

  };

  const errors = validateConfig(payload);

  if (errors.length > 0) {
    await SwalError(errors.join('\n'));
    return Promise.reject(new Error('Validation failed'));
  }

  SwalLoading('Saving…', 'Please wait while we save your configuration.');

  try{
    const resp = await fetch('/api/config', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify(payload)
    });

    // Success
    await SwalSuccess('Preferences saved!');
    console.log('Saved:', data);

    return data; // resolve with backend response
  } catch (err) {
    console.error('SaveConfig error:', err);
    throw err; // rethrow for caller .catch()
  } finally {
    if (Swal.isVisible() && Swal.isLoading()) Swal.close();
  }
}

/* ------------------------------------------------------------------------------------------------------*/
async function loadConfig() {
  const resp = await fetch('/api/config', { method: 'GET' });
  const cfg = await resp.json();

  // Destructure (optional, makes it easy to reuse values later)
  const {
    home_z_offset,
    HomeOffset1Val,
    HomeOffset2Val,
    HomeOffset3Val,
    platformZShift,
    stpr_max_speed,
    stpr_fst_speed,
    stpr_slw_speed,
    stpr_acc_speed,
    stpr_mtr_steps,
    stpr_mtr_mstep,
    stpr_thrd_lead,

    darkModeToggle,
    power_option_A,
    power_option_B,
    power_option_C,
    power_option_D,

    esp32_ssid,
    esp32_pswd,
    esp32_hostname,
    netwrk_ssid,
    netwrk_pswd,
    HomeOffset1Lbl,
    HomeOffset2Lbl,
    HomeOffset3Lbl,
    powerLabelA,
    powerLabelB,
    powerLabelC,
    powerLabelD,
    pageTitle
  } = cfg;

  // Safely assign values only if the elements exist
  setValueSafe("home_z_offset" , home_z_offset);
  setValueSafe("HomeOffset1Val", HomeOffset1Val);
  setValueSafe("HomeOffset2Val", HomeOffset2Val);
  setValueSafe("HomeOffset3Val", HomeOffset3Val);
  setValueSafe("platformZShift", platformZShift);

  setValueSafe("stpr_max_speed", stpr_max_speed);
  setValueSafe("stpr_fst_speed", stpr_fst_speed);
  setValueSafe("stpr_slw_speed", stpr_slw_speed);
  setValueSafe("stpr_acc_speed", stpr_acc_speed);
  setValueSafe("stpr_mtr_steps", stpr_mtr_steps);
  setValueSafe("stpr_mtr_mstep", stpr_mtr_mstep);
  setValueSafe("stpr_thrd_lead", stpr_thrd_lead);

  setSmartSafe("darkModeToggle", darkModeToggle);
  setSmartSafe("power_option_A", !power_option_A);
  setSmartSafe("power_option_B", !power_option_B);
  setSmartSafe("power_option_C", !power_option_C);
  setSmartSafe("power_option_D", !power_option_D);

  setValueSafe("esp32_ssid",     esp32_ssid ?? "");
  setValueSafe("esp32_pswd",     esp32_pswd ?? "");
  setValueSafe("esp32_hostname", esp32_hostname ?? "");
  setValueSafe("netwrk_ssid",    netwrk_ssid ?? "");
  setValueSafe("netwrk_pswd",    netwrk_pswd ?? "");
  setValueSafe("HomeOffset1Lbl", HomeOffset1Lbl ?? ""),
  setValueSafe("HomeOffset2Lbl", HomeOffset2Lbl ?? ""),
  setValueSafe("HomeOffset3Lbl", HomeOffset3Lbl ?? ""),
  setValueSafe("powerLabelA",    powerLabelA ?? "");
  setValueSafe("powerLabelB",    powerLabelB ?? "");
  setValueSafe("powerLabelC",    powerLabelC ?? "");
  setValueSafe("powerLabelD",    powerLabelD ?? "");
  setValueSafe("pageTitle",      pageTitle ?? "");

  window.cfgSelected = {
    HomeOffset1Val: cfg.HomeOffset1Val,
    HomeOffset2Val: cfg.HomeOffset2Val,
    HomeOffset3Val: cfg.HomeOffset3Val,

    HomeOffset1Lbl: cfg.HomeOffset1Lbl,
    HomeOffset2Lbl: cfg.HomeOffset2Lbl,
    HomeOffset3Lbl: cfg.HomeOffset3Lbl,

    platformZShift: cfg.platformZShift,
    darkModeToggle: cfg.darkModeToggle,

    power_option_A: cfg.power_option_A,
    power_option_B: cfg.power_option_B,
    power_option_C: cfg.power_option_C,
    power_option_D: cfg.power_option_D,

    powerLabelA:    cfg.powerLabelA,
    powerLabelB:    cfg.powerLabelB,
    powerLabelC:    cfg.powerLabelC,
    powerLabelD:    cfg.powerLabelD,

    pageTitle:      cfg.pageTitle
  };

  window.dispatchEvent(new Event('config-loaded'));
  
}